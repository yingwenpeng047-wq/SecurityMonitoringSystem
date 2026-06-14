#include "encodevideo.h"

EncodeVideo::EncodeVideo():QThread()
{
    //1.注册组件
    av_register_all();
    //成员变量的赋值
    this->formatContext=avformat_alloc_context();
    this->packet=av_packet_alloc();
    this->pktIndex=0;
    this->number=0;
    this->isRun=false;
    this->isStop=false;
    this->con=ModelControl::getInstance();
    this->recordModel=this->con->createModel("tbl_record");
    this->photoModel=this->con->createModel("tbl_photo");
    this->userModel=this->con->createModel("tbl_user");
    this->settingModel=this->con->createModel("tbl_setting");
}

//准备工作  全部依照文件，最终输出的文件来重复执行
void EncodeVideo::initEncode(int width,int height,QString videoPath)
{
    this->videoPath=videoPath;
    this->width=width;
    this->height=height;
    //2.通过文件后缀得到最佳的输出格式
    //猜的路径
    AVOutputFormat *outputFormat=av_guess_format(nullptr,videoPath.toStdString().c_str(),nullptr);//
    if(outputFormat==nullptr)
    {
        qDebug()<<"av_guess_format fail";
        return;
    }
    else {
        qDebug()<<"av_guess_format success";
    }
    //2-1.设置文件格式
    this->formatContext->oformat=outputFormat;
    //3打开视频流
    //参数：实际路径、写入
    int res=avio_open(&this->formatContext->pb,videoPath.toStdString().c_str(),AVIO_FLAG_WRITE);
    if(res<0)
    {
        qDebug()<<"avio_open fail";
        return;
    }
    else {
        qDebug()<<"avio_open success";
    }
    //3-1.新建视频流
    AVStream *newStream=avformat_new_stream(this->formatContext,nullptr);
    if(newStream==nullptr)
    {
        qDebug()<<"avformat_new_stream fail";
        return;
    }
    else {
        qDebug()<<"avformat_new_stream success";
    }
    //3-2.编码器的上下文环境 对象初始化
    this->codecContext=newStream->codec;
    //3-3.设置视频基本信息
    this->codecContext->width=width;//800;       //编码视频文件宽度
    this->codecContext->height=height;//368;      //编码视频文件高度
    this->codecContext->bit_rate=579000; //编码视频文件的码率---单位时间内传送的比特数,码率越高约清晰，细节越多，但是同样体积也越大
    this->codecContext->framerate={24,1};//编码视频文件帧率--1s24帧
    this->codecContext->time_base={1,24};//编码视频文件时间基--
    //3-4.设置视频高级设置信息
    this->codecContext->gop_size=10;     //I/P/B   以10帧为一组
    this->codecContext->qmax=51;         //清晰度
    this->codecContext->qmin=10;         //清晰度
    this->codecContext->max_b_frames=0;  //B帧压缩为0
    this->codecContext->pix_fmt=AV_PIX_FMT_YUV420P;         //YUV格式
    this->codecContext->codec_type=AVMEDIA_TYPE_VIDEO;      //编码类型
    this->codecContext->codec_id=outputFormat->video_codec; //编码ID
    //4.查找编码器
    AVCodec *encodec=avcodec_find_encoder(this->codecContext->codec_id);
    res=avcodec_open2(this->codecContext,encodec,nullptr);
    if(res!=0)
    {
        qDebug()<<"avcodec_open2 fail";
        return;
    }
    else {
        qDebug()<<"avcodec_open2 success";
    }
    //5.写头帧数据
    res=avformat_write_header(this->formatContext,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_write_header fail";
    }
    else {
        qDebug()<<"avformat_write_header success";
    }
}



//写尾帧
void EncodeVideo::writeTrailer()
{
    //写尾帧信息
    av_write_trailer(this->formatContext);
    //关闭视频流
    avio_close(this->formatContext->pb);
    //关闭视频文件上下文环境对象
    avformat_free_context(this->formatContext);
}





void EncodeVideo::threadPause()
{
    if(this->isRun==true)
    {
        this->isRun=false;
    }
}

void EncodeVideo::threadResume()
{
    if(this->isRun==false)
    {
        this->isRun=true;
    }
}

void EncodeVideo::threadEnd()
{

}

void EncodeVideo::freeformatContext()
{
    //关闭视频流
    avio_close(this->formatContext->pb);
    //关闭视频文件上下文环境对象
    avformat_free_context(this->formatContext);
}

void EncodeVideo::run()
{ 
    while(this->isStop==false)
    {
        if(this->isRun==true)
        {
            if(this->YUVQueue.size()==0)                                      //解码一开始一帧还没结束，线程切到编码了，直接continue
            {                                                                 //CPU轮片轮到编码，但是之前解码的已经编码完成了，而且没有新的帧到来
                continue;                                                     //解码文件已经没有数据了，编码也接收不到数据
            }
            qDebug()<<"this->YUVQueue.size()="<<this->YUVQueue.size();
            //从队列中取出AVFrame
            AVFrame *currentYUV=this->YUVQueue.dequeue();
            //6.将AVFrame数据交给编码器
            int res=avcodec_send_frame(this->codecContext,currentYUV);
            if(res!=0)
            {
                qDebug()<<"avcodec_send_frame fail";
            }
            else {
                qDebug()<<"avcodec_send_frame success";
            }
            while(res>=0)
            {
                currentYUV->pts=this->pktIndex++;                               //设置当前帧的显示时间戳，pts的单位是时间基，即1/24s
                qDebug()<<"this->pktIndex="<<this->pktIndex;
                //7.将像素数据转成压缩数据
                res=avcodec_receive_packet(this->codecContext,this->packet);
                if(res!=0)
                {
                    qDebug()<<"avcodec_receive_packet fail";
                    break;
                }
                else {
                    qDebug()<<"avcodec_receive_packet success";
                }
                //8.写一帧压缩数据到文件中formatContext
                res=av_interleaved_write_frame(this->formatContext,this->packet);
                if(res!=0)
                {
                    qDebug()<<"av_interleaved_write_frame fail";
                }
                else {
                    //帧数++，判断是否已经到达时长，然后执行写尾帧，然后插入数据库
                        this->number++;
                        if(number==1)                       //首帧照片
                        {
                            emit this->firstFrame();
                        }
                        else if(this->number==4310)
                        {
                            emit videoEnd();
                        }
                        else if(this->number==4320)       //结束
                        {     
                            //写尾帧
                            writeTrailer();

                            //插入数据库
                            int photoid=this->photoModel->getLastPhoto()->getPhotoid();
                            int userid=this->userModel->getLastUser()->getUserid();
                            int num=4320;
                            QString videopath=this->videoPath;
                            this->recordModel->addVideoRecord(photoid,userid,videopath,num);            //视频记录加入数据库
                            //资源重建
                            this->formatContext=avformat_alloc_context();
                            this->packet=av_packet_alloc();
                            this->pktIndex=0;
                            this->initEncode(this->width,this->height,this->settingModel->getTbl_settingInfo()->getVideoPath()+"/"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")+".H264");
                            this->number=0;
                        }
                    qDebug()<<"av_interleaved_write_frame success";
                }
            }
            av_packet_unref(this->packet);
        }
    }
    qDebug()<<"编码结束";
}

void EncodeVideo::receiveYUV(AVFrame *yuv)
{
    this->YUVQueue.enqueue(yuv);
}

//void EncodeVideo::closeFile()
//{
//    qDebug()<<"收到解码通知结束  执行writeTrailer";
//    this->flag=false;
//    this->writeTrailer();
//}
