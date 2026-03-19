#include "excelexporter.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>

bool ExcelExporter::exportStudents(const QString& filePath, const QVector<Student>& students)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << "\xEF\xBB\xBF";
    stream << QString::fromUtf8("学号,姓名,性别,班级,是否录入人脸") << "\n";
    for (const Student& s : students) {
        stream << escapeCSV(s.studentId) << ","
               << escapeCSV(s.name) << ","
               << escapeCSV(s.gender) << ","
               << escapeCSV(s.className) << ","
               << (s.faceData.isEmpty() ? QString::fromUtf8("否") : QString::fromUtf8("是")) << "\n";
    }
    file.close();
    return true;
}

bool ExcelExporter::exportExams(const QString& filePath, const QVector<Exam>& exams)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << "\xEF\xBB\xBF";
    stream << QString::fromUtf8("考试ID,考试名称,科目,时长(分钟),座位行数,座位列数,总座位数,开始时间,状态") << "\n";
    for (const Exam& e : exams) {
        QString statusStr;
        switch (e.status) {
        case 0: statusStr = QString::fromUtf8("未开始"); break;
        case 1: statusStr = QString::fromUtf8("进行中"); break;
        case 2: statusStr = QString::fromUtf8("已结束"); break;
        default: statusStr = QString::fromUtf8("未知"); break;
        }
        stream << e.id << ","
               << escapeCSV(e.name) << ","
               << escapeCSV(e.subject) << ","
               << e.duration << ","
               << e.rows << ","
               << e.cols << ","
               << e.totalSeats << ","
               << escapeCSV(e.startTime.toString("yyyy-MM-dd hh:mm:ss")) << ","
               << escapeCSV(statusStr) << "\n";
    }
    file.close();
    return true;
}

bool ExcelExporter::exportWarnings(const QString& filePath, const QVector<QVariantMap>& warnings)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << "\xEF\xBB\xBF";
    stream << QString::fromUtf8("序号,学号,考试ID,警告类型,警告时间,描述") << "\n";
    int index = 1;
    for (const QVariantMap& w : warnings) {
        stream << index++ << ","
               << escapeCSV(w["student_id"].toString()) << ","
               << w["exam_id"].toInt() << ","
               << escapeCSV(w["warning_type"].toString()) << ","
               << escapeCSV(w["warning_time"].toString()) << ","
               << escapeCSV(w["description"].toString()) << "\n";
    }
    file.close();
    return true;
}

bool ExcelExporter::exportExamReport(const QString& filePath, int examId, const QString& examName,
                                      const QVector<QVariantMap>& attendance, const QVector<QVariantMap>& warnings)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << "\xEF\xBB\xBF";
    stream << QString::fromUtf8("考试监考报告") << "\n";
    stream << QString::fromUtf8("考试名称:") << "," << escapeCSV(examName) << "\n";
    stream << QString::fromUtf8("考试ID:") << "," << examId << "\n";
    stream << QString::fromUtf8("导出时间:") << "," << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
    stream << "\n";
    stream << QString::fromUtf8("一、考生出勤情况") << "\n";
    stream << QString::fromUtf8("学号,座位行,座位列,状态") << "\n";
    for (const QVariantMap& a : attendance) {
        stream << escapeCSV(a["student_id"].toString()) << ","
               << a["seat_row"].toInt() << ","
               << a["seat_col"].toInt() << ","
               << escapeCSV(a["status"].toString()) << "\n";
    }
    stream << "\n";
    stream << QString::fromUtf8("二、警告记录") << "\n";
    stream << QString::fromUtf8("序号,学号,警告类型,警告时间,描述") << "\n";
    int index = 1;
    for (const QVariantMap& w : warnings) {
        stream << index++ << ","
               << escapeCSV(w["student_id"].toString()) << ","
               << escapeCSV(w["warning_type"].toString()) << ","
               << escapeCSV(w["warning_time"].toString()) << ","
               << escapeCSV(w["description"].toString()) << "\n";
    }
    stream << "\n";
    stream << QString::fromUtf8("三、统计信息") << "\n";
    stream << QString::fromUtf8("总出勤人数:") << "," << attendance.size() << "\n";
    stream << QString::fromUtf8("总警告次数:") << "," << warnings.size() << "\n";
    file.close();
    return true;
}

QVector<Student> ExcelExporter::importStudents(const QString& filePath)
{
    QVector<Student> students;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return students;
    }
    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    QString header = stream.readLine();
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList fields = line.split(',');
        if (fields.size() >= 4) {
            Student s;
            s.studentId = fields[0].trimmed();
            s.name = fields[1].trimmed();
            s.gender = fields[2].trimmed();
            s.className = fields[3].trimmed();
            if (!s.studentId.isEmpty() && !s.name.isEmpty()) {
                students.append(s);
            }
        }
    }
    file.close();
    return students;
}

QString ExcelExporter::escapeCSV(const QString& value)
{
    if (value.contains(',') || value.contains('"') || value.contains('\n')) {
        QString escaped = value;
        escaped.replace("\"", "\"\"");
        return "\"" + escaped + "\"";
    }
    return value;
}
