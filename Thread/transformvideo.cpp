#include "transformvideo.h"

TransformVideo::TransformVideo():QThread()
{
    //1.注册组件
    av_register_all();
    this->isRun=false;
    this->isStop=false;
}

TransformVideo::~TransformVideo()
{

}

QString TransformVideo::getFilePath() const
{
    return filePath;
}

void TransformVideo::setFilePath(const QString &value)
{
    filePath = value;
}

QString TransformVideo::getFileName() const
{
    return fileName;
}

void TransformVideo::setFileName(const QString &value)
{
    fileName = value;
}

void TransformVideo::threadPause()
{
    if(this->isRun==true)
    {
        this->isRun=false;
    }
}

void TransformVideo::threadResume()
{
    if(this->isRun==false)
    {
        this->isRun=true;
    }
}

void TransformVideo::openH246File()
{
    this->inFormatContext=avformat_alloc_context();
    this->outFormatContext=avformat_alloc_context();
    this->pkt=(AVPacket*)malloc(sizeof(AVPacket));
    this->videoIndex=-1;
    //2.打开一个已经存在的H264文件
    int res=avformat_open_input(&this->inFormatContext,this->filePath.toStdString().c_str(),nullptr,nullptr);
    if(res!=0)
    {
        qDebug()<<"avformat_open_input fail";
        return;
    }
    else {
        qDebug()<<"avformat_open_input success";
    }
    //3.获取视频文件信息(查找视频流)
    res=avformat_find_stream_info(this->inFormatContext,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_find_stream_info fail";
        return;
    }
    else {
        qDebug()<<"avformat_find_stream_info success";
    }
    //4.判断是否为视频流
    for (int i=0;i<this->inFormatContext->nb_streams;i++)
    {
        if(this->inFormatContext->streams[i]->codec->codec_type==AVMEDIA_TYPE_VIDEO)
        {
            this->videoIndex=i;
            break;
        }
    }
    if(this->videoIndex==-1)
    {
        qDebug()<<"video stream not found";
        return;
    }
    else {
        qDebug()<<"video stream is found this->videoIndex="<<this->videoIndex;
    }

}

void TransformVideo::transformToMp4()
{
    //5.通过输入文件后缀，猜输出格式
    this->outputFormat=av_guess_format(nullptr,this->fileName.toStdString().c_str(),nullptr);
    if(this->outputFormat==nullptr)
    {
        qDebug()<<"av_guess_format fail";
        return;
    }
    else {
        qDebug()<<"av_guess_format success";
    }
    //5.1设置输出文件的格式
    this->outFormatContext->oformat=this->outputFormat;
    //6.打开输出文件,如果文件不存在则创建
    int res=avio_open(&this->outFormatContext->pb,this->fileName.toStdString().data(),AVIO_FLAG_WRITE);
    if(res<0)
    {
        qDebug()<<"avio_open fail";
        return;
    }
    else {
        qDebug()<<"avio_open success";
    }
    //6.1创建新的视频流
    AVStream *newAVStream=avformat_new_stream(this->outFormatContext,nullptr);
    if(newAVStream==nullptr)
    {
        qDebug()<<"avformat_new_stream fail";
        return;
    }
    else {
        qDebug()<<"avformat_new_stream success";
    }
    //6.2参数设置
    avcodec_parameters_copy(newAVStream->codecpar,this->inFormatContext->streams[this->videoIndex]->codecpar);//类似于memcpy，从源文件的流中拷贝到新建的视频流中
    //6.3默认配置
    newAVStream->codecpar->codec_tag=0;
    //6.4写头帧信息
    res=avformat_write_header(this->outFormatContext,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_write_header fail";
        return;
    }
    else {
        qDebug()<<"avformat_write_header success";
    }
    //6.5生成一个新的码流数据
    int size=newAVStream->codecpar->width * newAVStream->codecpar->height;
    res=av_new_packet(this->pkt,size);
    if(res!=0)
    {
        qDebug()<<"av_new_packet fail";
        return;
    }
    else {
        qDebug()<<"av_new_packet success";
    }
    //7.循环转码
    int frameCount=0;                                               //帧数
    while(av_read_frame(this->inFormatContext,this->pkt)==0)        //==0读到数据了
    {
        qDebug()<<"this->pkt->stream_index="<<this->pkt->stream_index;
        //读到的源文件的码流数据是否为视频流
        if(this->pkt->stream_index==this->videoIndex)
        {
            frameCount++;
            qDebug()<<"frameCount="<<frameCount;
            //I帧：关键帧
            //P帧：预测帧    压缩率小于B帧
            //B帧：帧间差    压缩率是最高的 最高达到200：1

            //转码时间核心计算
            if(this->pkt->pts==AV_NOPTS_VALUE)                      //没有数据
            {
                //时间基转换
                AVRational timebase1=this->inFormatContext->streams[this->videoIndex]->time_base;
                //两帧之间的时长
                int64_t duration=(double)AV_TIME_BASE/(double)av_q2d(this->inFormatContext->streams[this->videoIndex]->r_frame_rate);
                //计算显示时间基
                this->pkt->pts=(double)(frameCount * duration)/(double)(av_q2d(timebase1) * AV_TIME_BASE);
                //解码时间基
                this->pkt->dts=this->pkt->pts;
                //时长计算
                this->pkt->duration=(double)duration/(double)(av_q2d(timebase1)*AV_TIME_BASE);
            }
            else if(this->pkt->dts<this->pkt->pts){                 //数据错误
                qDebug()<<"error";
                continue;
            }
            //正常情况
            //解码时间基转换       I帧
            this->pkt->dts=av_rescale_q_rnd(this->pkt->dts,this->inFormatContext->streams[this->videoIndex]->time_base,newAVStream->time_base,(AVRounding)(AV_ROUND_INF | AV_ROUND_PASS_MINMAX));
            //显示时间基转换       P帧
            this->pkt->pts=av_rescale_q_rnd(this->pkt->pts,this->inFormatContext->streams[this->videoIndex]->time_base,newAVStream->time_base,(AVRounding)(AV_ROUND_INF | AV_ROUND_PASS_MINMAX));
            //两帧时间时长         B帧
            this->pkt->duration=av_rescale_q(this->pkt->duration,this->inFormatContext->streams[this->videoIndex]->time_base,newAVStream->time_base);
            //计算数据在流中位置
            this->pkt->pos=-1;
            this->pkt->flags |=AV_PKT_FLAG_KEY;
            this->pkt->stream_index=0;
            //向导出的文件中写一帧
            av_interleaved_write_frame(this->outFormatContext,this->pkt);
        }
        //重置packet
        av_packet_unref(this->pkt);
    }
    //写尾帧
    av_write_trailer(this->outFormatContext);
    //关闭视频流
    avio_close(this->outFormatContext->pb);
    //释放输出文件上下文环境指针
    av_free(this->outFormatContext);
    //关闭输入的文件上下文环境指针
    avformat_close_input(&this->inFormatContext);
    //释放输入文件上下文环境指针
    av_free(this->inFormatContext);
    qDebug()<<"转码成功";
}


void TransformVideo::run()
{
    while (this->isStop==false) {
        if(this->isRun==true)
        {
            this->transformToMp4();
            this->isRun=false;  //转完一次自己停止
        }
    }
}


