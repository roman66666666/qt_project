#ifndef STUDENT_H
#define STUDENT_H

#include <QString>
#include <QDateTime>

struct Student
{
    int id = 0;
    QString studentId;
    QString name;
    QString gender;
    QString className;
    QByteArray faceData;
    QDateTime createdAt;
    
    bool isValid() const { return !studentId.isEmpty(); }
};

#endif
