#ifndef FIRSTFRAMEINFO_H
#define FIRSTFRAMEINFO_H

#include <QString>
#include <QImage>

class FirstFrameInfo
{
public:
    FirstFrameInfo();

    int getUserid() const;
    void setUserid(int value);

    QString getPhotoPath() const;
    void setPhotoPath(const QString &value);

    QImage getImage() const;
    void setImage(const QImage &value);

private:
    int userid;
    QString photoPath;
    QImage image;
};

#endif // FIRSTFRAMEINFO_H
