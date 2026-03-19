#ifndef EXCELEXPORTER_H
#define EXCELEXPORTER_H

#include <QString>
#include <QVector>
#include <QVariantMap>
#include "../models/student.h"
#include "../models/exam.h"

class ExcelExporter
{
public:
    static bool exportStudents(const QString& filePath, const QVector<Student>& students);
    static bool exportExams(const QString& filePath, const QVector<Exam>& exams);
    static bool exportWarnings(const QString& filePath, const QVector<QVariantMap>& warnings);
    static bool exportExamReport(const QString& filePath, int examId, const QString& examName,
                                  const QVector<QVariantMap>& attendance, const QVector<QVariantMap>& warnings);
    static QVector<Student> importStudents(const QString& filePath);

private:
    static QString escapeCSV(const QString& value);
};

#endif
