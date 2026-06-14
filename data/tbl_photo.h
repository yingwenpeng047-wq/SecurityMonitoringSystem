#ifndef TBL_PHOTO_H
#define TBL_PHOTO_H

#include <QString>
#include <QMetaType>

class Tbl_photo
{
public:
    Tbl_photo();

    int getPhotoid() const;
    void setPhotoid(int value);

    int getUserid() const;
    void setUserid(int value);

    QString getPhotoname() const;
    void setPhotoname(const QString &value);

    QString getPhotosize() const;
    void setPhotosize(const QString &value);

    QString getPhotoDimension() const;
    void setPhotoDimension(const QString &value);

    QString getPhotoPath() const;
    void setPhotoPath(const QString &value);

    int getPhototype() const;
    void setPhototype(int value);

private:
    int photoid;            //图片编号
    int userid;             //用户id--用于记录是谁截取的图片
    QString photoname;      //图片名称
    QString photosize;      //图片大小
    QString photoDimension; //图片尺寸
    QString photoPath;      //图片路径
    int phototype;          //图片类型 0--首帧图片  1--截图
};

//在全局范围内注册自定义类型
Q_DECLARE_METATYPE(Tbl_photo)
Q_DECLARE_METATYPE(Tbl_photo*)

#endif // TBL_PHOTO_H
