#ifndef EXAM_H
#define EXAM_H

#include <QString>
#include <QDateTime>

struct Exam
{
    int id = 0;
    QString name;
    QString subject;
    int duration = 120;
    int totalSeats = 30;
    int rows = 5;
    int cols = 6;
    QDateTime startTime;
    QDateTime endTime;
    int status = 0;
    QDateTime createdAt;
    
    bool isValid() const { return id > 0; }
};

#endif
