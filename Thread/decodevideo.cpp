#include "decodevideo.h"

DecodeVideo::DecodeVideo()
{
    //1.注册组件    有且仅有一次
    av_register_all();
    avdevice_register_all();             //硬件设备(摄像头)的注册组件
    this->rate=1;
    this->index=1;                       //当前第几帧
    this->isRun=false;                   //记得改成false
    this->isStop=false;
    this->needUpdate=false;
}

//最好用jpg,内存占用小一点，但是清晰度就相对没那么高

/**解码准备工作
*@brief initDecode
*/
void DecodeVideo::initDecode(QString filePath,int index)
{
    int res=0;
    this->filePath=filePath;
    //2.打开视频文件
    if(index==0)
    {
        //formatContext类似于C语言中的文件指针，是个结构体，但是功能更加强大，这句代码相当于给他开空间了
        this->formatContext = avformat_alloc_context(); //指针初始化，开空间
        //利用这个函数打开指定路径的视频文件，同时将文件格式储存到了formatContext中去，返回值为res，若不是0则打开失败，是0就打开成功
        res=avformat_open_input(&this->formatContext,filePath.toStdString().c_str(),nullptr,nullptr);//"../video/Warcraft3_End.avi"
        if(res!=0)
        {
            qDebug()<<"avformat_open_input fail";
            return;
        }
        else {
            qDebug()<<"avformat_open_input success";
        }
    }
    //2.打开摄像头设备
    else if(index==1)
    {
        this->formatContext=avformat_alloc_context();
        AVInputFormat *ifmt=av_find_input_format("dshow");      //代表打开本机摄像头
        res=avformat_open_input(&this->formatContext,filePath.toStdString().c_str(),ifmt,nullptr);//video=Ysd-Anzija
        if(res!=0)
        {
            qDebug()<<"open camera fail";
            return;                                             //新的摄像头在这就已经结束了
        }
        else {
            qDebug()<<"open camera success";
        }
    }
    //3.获取视频信息
    res=avformat_find_stream_info(this->formatContext,nullptr);//返回值具体代表流的数量
    if(res<0)
    {
        qDebug()<<"avformat_find_stream_info fail";
        return;
    }
    else {
        qDebug()<<"avformat_find_stream_info success";
    }
    //4.判断是否为视频流，是否有视频流
    this->video_input=-1;
    for(int i=0;i<this->formatContext->nb_streams;i++)  //遍历视频中的所有流
    {
        if(this->formatContext->streams[i]->codec->codec_type== AVMEDIA_TYPE_VIDEO)
        {
            this->video_input=i;
            break;
        }
    }
    if(this->video_input==-1)
    {
        qDebug()<<"video_input not find";
        return;
    }
    else {
        qDebug()<<"video_input find video_input= "<<video_input;
    }
    //5.查找解码器
    this->codecContext=this->formatContext->streams[this->video_input]->codec;
    this->decoder=avcodec_find_decoder(this->codecContext->codec_id);        //真正的解码器
    if(this->decoder==nullptr)
    {
        qDebug()<<"avcodec_find_decoder fail";
        return;
    }
    else {
        qDebug()<<"avcodec_find_decoder success";
    }
    //6.打开解码器
    res=avcodec_open2(this->codecContext,this->decoder,nullptr);
    if(res!=0)
    {
        qDebug()<<"avcodec_open2 fail";
        return;
    }
    else {
        qDebug()<<"avcodec_open2 success";
        this->width=this->codecContext->width;          //如果摄像头出问题了，根本没设置宽度和高度
        this->height=this->codecContext->height;
    }
    this->initRGB();
    this->initYUV();
}


/**像素数据，准备工作
*@brief initRGB
*/
void DecodeVideo::initRGB()
{
    int res=0;
    //7.码流数据、像素数据的初始化
    //码流数据初始化
    this->packet=static_cast<AVPacket*>(malloc(sizeof(AVPacket)));
    this->size=this->codecContext->width * this->codecContext->height;
    res=av_new_packet(this->packet,size);
    if(res!=0)
    {
        qDebug()<<"av_new_packet fail";
        return;
    }
    else {
        qDebug()<<"av_new_packet success";
    }
    //像素数据初始化
    this->picture=av_frame_alloc();
    this->pictureRGB=av_frame_alloc();
    //像素数据信息设置必须使用原解码器上下文环境中获取
    this->pictureRGB->width=this->codecContext->width;
    this->pictureRGB->height=this->codecContext->height;
    this->pictureRGB->format=this->codecContext->pix_fmt;
    //解码缓冲区
    this->imgByteRGB=avpicture_get_size(AV_PIX_FMT_RGB32,this->codecContext->width,this->codecContext->height);
    this->buffRGB=(uint8_t*)av_malloc(sizeof(uint8_t) * this->imgByteRGB);
    avpicture_fill((AVPicture*)this->pictureRGB,this->buffRGB,AV_PIX_FMT_RGB32,this->codecContext->width,this->codecContext->height);

    //制定RGB图像规则,删除无效数据
    this->SwsContextRGB=sws_getContext(this->codecContext->width,
                                       this->codecContext->height,
                                       this->codecContext->pix_fmt,
                                       this->codecContext->width,
                                       this->codecContext->height,
                                       AV_PIX_FMT_RGB32,SWS_BICUBIC,
                                       nullptr,nullptr,nullptr);
    qDebug()<<"RGB准备工作完成";
}



/**YUV数据，准备工作
*@brief initYUV
*/
void DecodeVideo::initYUV()
{
    //YUV数据初始化
    this->pictureYUV=av_frame_alloc();
    //像素数据信息设置必须使用原解码器上下文环境中获取
    this->pictureYUV->width=this->codecContext->width;
    this->pictureYUV->height=this->codecContext->height;
    this->pictureYUV->format=this->codecContext->pix_fmt;
    //解码缓冲区
    this->imgByteYUV=avpicture_get_size(AV_PIX_FMT_YUV420P,this->codecContext->width,this->codecContext->height);
    this->bufferYUV=(uint8_t*)av_malloc(sizeof(uint8_t) * this->imgByteYUV);
    avpicture_fill((AVPicture*)this->pictureYUV,bufferYUV,AV_PIX_FMT_YUV420P,this->codecContext->width,this->codecContext->height);

    //制定YUV图像规则,删除无效数据
    this->SwsContextYUV=sws_getContext(this->codecContext->width,
                                       this->codecContext->height,
                                       this->codecContext->pix_fmt,
                                       this->codecContext->width,
                                       this->codecContext->height,
                                       AV_PIX_FMT_YUV420P,
                                       SWS_BICUBIC,
                                       nullptr,nullptr,nullptr);
    qDebug()<<"YUV准备工作完成";
}



/**释放解码器，释放文件
*@brief close
*/
void DecodeVideo::close()
{
    //释放解码器
    avcodec_close(this->codecContext);
    //释放文件
    avformat_close_input(&this->formatContext);
}


int DecodeVideo::getWidth() const
{
    return width;
}

int DecodeVideo::getHeight() const
{
    return height;
}

void DecodeVideo::threadPause()
{
    if(this->isRun==true)
    {
        this->isRun=false;
    }
}

void DecodeVideo::threadResume()
{
    if(this->isRun==false)
    {
        this->isRun=true;
    }
}

void DecodeVideo::threadStop()
{
    this->isStop = true;  // 标记线程退出
    this->isRun = false;  // 停止运行
}

bool DecodeVideo::getIsRun() const
{
    return isRun;
}

void DecodeVideo::setIsRun(bool value)
{
    isRun = value;
}

int DecodeVideo::getIndex() const
{
    return index;
}

void DecodeVideo::setIndex(int value)
{
    index = value;
}

double DecodeVideo::getRate() const
{
    return rate;
}

void DecodeVideo::setRate(double value)
{
    rate = value;
}

QString DecodeVideo::getFilePath() const
{
    return filePath;
}

void DecodeVideo::setFilePath(const QString &value)
{
    filePath = value;
}

bool DecodeVideo::getIsStop() const
{
    return isStop;
}

void DecodeVideo::setIsStop(bool value)
{
    isStop = value;
}

AVFormatContext *DecodeVideo::getFormatContext() const
{
    return formatContext;
}

void DecodeVideo::setFormatContext(AVFormatContext *value)
{
    formatContext = value;
}

void DecodeVideo::freeformatContext()
{
    avformat_close_input(&this->formatContext);
}

bool DecodeVideo::getNeedUpdate() const
{
    return needUpdate;
}

void DecodeVideo::setNeedUpdate(bool value)
{
    needUpdate = value;
}


/**解码视频核心逻辑
*@brief run
*/
void DecodeVideo::run()
{
    //FILE *YUVfp=fopen("../fileout/test.yuv","wb+");
    while(this->isStop==false)
    {
        if(this->isRun==true)
        {
             //8.视频文件中读取一帧压缩数据进行解码
            if(av_read_frame(this->formatContext,this->packet)==0)
            {
                //判断读取到的码流数据是否是视频流
                if(this->packet->stream_index==this->video_input)
                {
                    int get_picture_ptr=-1;
                    //将一帧压缩数据  解码完 将解码数据放在picture中
                    avcodec_decode_video2(this->codecContext,this->picture,&get_picture_ptr,this->packet);
                    if(get_picture_ptr!=0)
                    {

                        //RGB
                        //解码出来的数据转成RGB
                        sws_scale(this->SwsContextRGB,
                                  this->picture->data,this->picture->linesize,0,this->picture->height,
                                  this->pictureRGB->data,this->pictureRGB->linesize);
                        this->frame=QImage((uchar*)this->buffRGB,this->codecContext->width,this->codecContext->height,QImage::Format_RGB32);
                        //发送自定义信号
                        emit sendImage(frame,this->index);
                        this->index++;

                        //QImage保存成图片文件
                        //this->frame.save(QString("../fileout/%1.jpg").arg(index++));


                        //YUV
                        sws_scale(this->SwsContextYUV,
                                  this->picture->data,this->picture->linesize,0,this->picture->height,
                                  this->pictureYUV->data,this->pictureYUV->linesize);
                        emit sendYUV(this->pictureYUV);
        //                //UV两个分量合起来一共占Y的1/2
        //                fwrite(this->pictureYUV->data[0],(size_t)this->size,1,YUVfp);     //Y分量
        //                fwrite(this->pictureYUV->data[1],(size_t)this->size/4,1,YUVfp);   //U分量
        //                fwrite(this->pictureYUV->data[2],(size_t)this->size/4,1,YUVfp);   //V分量

        //                //qDebug()<<"解码保存一帧图片index= "<<index;
        //                index++;
                        double delay =40/rate;
                        msleep((unsigned long)delay);
                        if(this->index==4321)
                        {
                            this->index=1;
                            emit end();             //告诉视屏播放那边要切换下一个视频了
                            qDebug()<<"end";
                        }
                    }
                }
            }
            av_packet_unref(this->packet);
        }
    }
    //fclose(YUVfp);
    //qDebug()<<"YUV文件保存OK"<<index;
    //释放解码器
    avcodec_close(this->codecContext);
    //释放文件
    avformat_close_input(&this->formatContext);
    //emit sendClose();
    qDebug()<<"解码完成 emit snedClose";
}








