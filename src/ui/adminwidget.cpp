#include "adminwidget.h"
#include "database/databasemanager.h"
#include "utils/excelexporter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QLabel>
#include <QHeaderView>

AdminWidget::AdminWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    refreshStudentTable();
    refreshExamTable();
    refreshWarningTable();
}

AdminWidget::~AdminWidget()
{
}

void AdminWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    QHBoxLayout *topLayout = new QHBoxLayout();
    
    QLabel *titleLabel = new QLabel(QString::fromUtf8("管理员控制面板"));
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    
    m_logoutBtn = new QPushButton(QString::fromUtf8("退出登录"));
    m_logoutBtn->setStyleSheet("background-color: #9E9E9E;");
    m_logoutBtn->setFixedWidth(100);
    
    topLayout->addWidget(titleLabel);
    topLayout->addStretch();
    topLayout->addWidget(m_logoutBtn);
    
    mainLayout->addLayout(topLayout);
    
    m_tabWidget = new QTabWidget();
    
    setupStudentTab();
    setupExamTab();
    setupWarningTab();
    setupDataTab();
    
    mainLayout->addWidget(m_tabWidget);
    
    connect(m_logoutBtn, &QPushButton::clicked, this, &AdminWidget::onLogoutClicked);
}

void AdminWidget::setupStudentTab()
{
    QWidget *tab = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(tab);
    
    QGroupBox *tableGroup = new QGroupBox(QString::fromUtf8("考生列表"));
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    
    m_studentTable = new QTableWidget();
    m_studentTable->setColumnCount(5);
    m_studentTable->setHorizontalHeaderLabels({
        QString::fromUtf8("序号"),
        QString::fromUtf8("学号"),
        QString::fromUtf8("姓名"),
        QString::fromUtf8("性别"),
        QString::fromUtf8("班级")
    });
    m_studentTable->horizontalHeader()->setStretchLastSection(true);
    m_studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    
    tableLayout->addWidget(m_studentTable);
    
    QHBoxLayout *tableBtnLayout = new QHBoxLayout();
    
    QPushButton *deleteBtn = new QPushButton(QString::fromUtf8("删除选中"));
    deleteBtn->setStyleSheet("background-color: #f44336;");
    
    QPushButton *refreshBtn = new QPushButton(QString::fromUtf8("刷新列表"));
    
    tableBtnLayout->addWidget(deleteBtn);
    tableBtnLayout->addWidget(refreshBtn);
    tableBtnLayout->addStretch();
    
    tableLayout->addLayout(tableBtnLayout);
    
    layout->addWidget(tableGroup, 2);
    
    QGroupBox *formGroup = new QGroupBox(QString::fromUtf8("添加/编辑考生"));
    QVBoxLayout *formLayout = new QVBoxLayout(formGroup);
    
    QFormLayout *form = new QFormLayout();
    
    m_studentIdEdit = new QLineEdit();
    m_studentNameEdit = new QLineEdit();
    m_studentGenderCombo = new QComboBox();
    m_studentGenderCombo->addItems({QString::fromUtf8("男"), QString::fromUtf8("女")});
    m_studentClassEdit = new QLineEdit();
    
    form->addRow(QString::fromUtf8("学号:"), m_studentIdEdit);
    form->addRow(QString::fromUtf8("姓名:"), m_studentNameEdit);
    form->addRow(QString::fromUtf8("性别:"), m_studentGenderCombo);
    form->addRow(QString::fromUtf8("班级:"), m_studentClassEdit);
    
    formLayout->addLayout(form);
    
    QPushButton *addBtn = new QPushButton(QString::fromUtf8("添加考生"));
    formLayout->addWidget(addBtn);
    
    formLayout->addSpacing(20);
    
    QPushButton *importBtn = new QPushButton(QString::fromUtf8("批量导入(CSV)"));
    importBtn->setStyleSheet("background-color: #2196F3;");
    
    QPushButton *exportBtn = new QPushButton(QString::fromUtf8("导出到CSV"));
    exportBtn->setStyleSheet("background-color: #FF9800;");
    
    formLayout->addWidget(importBtn);
    formLayout->addWidget(exportBtn);
    
    formLayout->addStretch();
    
    layout->addWidget(formGroup, 1);
    
    connect(addBtn, &QPushButton::clicked, this, &AdminWidget::onAddStudentClicked);
    connect(deleteBtn, &QPushButton::clicked, this, &AdminWidget::onDeleteStudentClicked);
    connect(importBtn, &QPushButton::clicked, this, &AdminWidget::onImportStudentsClicked);
    connect(exportBtn, &QPushButton::clicked, this, &AdminWidget::onExportStudentsClicked);
    connect(refreshBtn, &QPushButton::clicked, this, &AdminWidget::refreshStudentTable);
    
    m_tabWidget->addTab(tab, QString::fromUtf8("考生管理"));
}

void AdminWidget::setupExamTab()
{
    QWidget *tab = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(tab);
    
    QGroupBox *tableGroup = new QGroupBox(QString::fromUtf8("考试列表"));
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    
    m_examTable = new QTableWidget();
    m_examTable->setColumnCount(7);
    m_examTable->setHorizontalHeaderLabels({
        QString::fromUtf8("ID"),
        QString::fromUtf8("考试名称"),
        QString::fromUtf8("科目"),
        QString::fromUtf8("时长(分钟)"),
        QString::fromUtf8("座位数"),
        QString::fromUtf8("开始时间"),
        QString::fromUtf8("状态")
    });
    m_examTable->horizontalHeader()->setStretchLastSection(true);
    m_examTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_examTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    
    tableLayout->addWidget(m_examTable);
    
    QHBoxLayout *tableBtnLayout = new QHBoxLayout();
    
    QPushButton *startBtn = new QPushButton(QString::fromUtf8("开始考试"));
    QPushButton *endBtn = new QPushButton(QString::fromUtf8("结束考试"));
    endBtn->setStyleSheet("background-color: #f44336;");
    QPushButton *deleteBtn = new QPushButton(QString::fromUtf8("删除考试"));
    deleteBtn->setStyleSheet("background-color: #9E9E9E;");
    
    tableBtnLayout->addWidget(startBtn);
    tableBtnLayout->addWidget(endBtn);
    tableBtnLayout->addWidget(deleteBtn);
    tableBtnLayout->addStretch();
    
    tableLayout->addLayout(tableBtnLayout);
    
    layout->addWidget(tableGroup, 2);
    
    QGroupBox *formGroup = new QGroupBox(QString::fromUtf8("创建考试"));
    QVBoxLayout *formLayout = new QVBoxLayout(formGroup);
    
    QFormLayout *form = new QFormLayout();
    
    m_examNameEdit = new QLineEdit();
    m_examSubjectEdit = new QLineEdit();
    m_examDurationSpin = new QSpinBox();
    m_examDurationSpin->setRange(30, 300);
    m_examDurationSpin->setValue(120);
    m_examDurationSpin->setSuffix(QString::fromUtf8(" 分钟"));
    
    m_examRowsSpin = new QSpinBox();
    m_examRowsSpin->setRange(1, 20);
    m_examRowsSpin->setValue(5);
    
    m_examColsSpin = new QSpinBox();
    m_examColsSpin->setRange(1, 20);
    m_examColsSpin->setValue(6);
    
    m_examStartTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime());
    
    form->addRow(QString::fromUtf8("考试名称:"), m_examNameEdit);
    form->addRow(QString::fromUtf8("科目:"), m_examSubjectEdit);
    form->addRow(QString::fromUtf8("考试时长:"), m_examDurationSpin);
    form->addRow(QString::fromUtf8("座位行数:"), m_examRowsSpin);
    form->addRow(QString::fromUtf8("座位列数:"), m_examColsSpin);
    form->addRow(QString::fromUtf8("开始时间:"), m_examStartTimeEdit);
    
    formLayout->addLayout(form);
    
    QPushButton *addBtn = new QPushButton(QString::fromUtf8("创建考试"));
    formLayout->addWidget(addBtn);
    
    formLayout->addStretch();
    
    layout->addWidget(formGroup, 1);
    
    connect(addBtn, &QPushButton::clicked, this, &AdminWidget::onAddExamClicked);
    connect(startBtn, &QPushButton::clicked, this, &AdminWidget::onStartExamClicked);
    connect(endBtn, &QPushButton::clicked, this, &AdminWidget::onEndExamClicked);
    connect(deleteBtn, &QPushButton::clicked, this, &AdminWidget::onDeleteExamClicked);
    
    m_tabWidget->addTab(tab, QString::fromUtf8("考试管理"));
}

void AdminWidget::setupWarningTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    
    QHBoxLayout *filterLayout = new QHBoxLayout();
    
    QLabel *examLabel = new QLabel(QString::fromUtf8("选择考试:"));
    m_warningExamCombo = new QComboBox();
    m_warningExamCombo->setMinimumWidth(200);
    
    QPushButton *refreshBtn = new QPushButton(QString::fromUtf8("刷新"));
    
    filterLayout->addWidget(examLabel);
    filterLayout->addWidget(m_warningExamCombo);
    filterLayout->addWidget(refreshBtn);
    filterLayout->addStretch();
    
    layout->addLayout(filterLayout);
    
    m_warningTable = new QTableWidget();
    m_warningTable->setColumnCount(5);
    m_warningTable->setHorizontalHeaderLabels({
        QString::fromUtf8("学号"),
        QString::fromUtf8("姓名"),
        QString::fromUtf8("警告类型"),
        QString::fromUtf8("描述"),
        QString::fromUtf8("时间")
    });
    m_warningTable->horizontalHeader()->setStretchLastSection(true);
    m_warningTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_warningTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    
    layout->addWidget(m_warningTable);
    
    QHBoxLayout *btnLayout = new QHBoxLayout();
    
    QPushButton *exportBtn = new QPushButton(QString::fromUtf8("导出警告记录"));
    exportBtn->setStyleSheet("background-color: #FF9800;");
    
    QPushButton *clearBtn = new QPushButton(QString::fromUtf8("清空警告记录"));
    clearBtn->setStyleSheet("background-color: #f44336;");
    
    btnLayout->addWidget(exportBtn);
    btnLayout->addWidget(clearBtn);
    btnLayout->addStretch();
    
    layout->addLayout(btnLayout);
    
    connect(exportBtn, &QPushButton::clicked, this, &AdminWidget::onExportWarningsClicked);
    connect(clearBtn, &QPushButton::clicked, this, &AdminWidget::onClearWarningsClicked);
    connect(refreshBtn, &QPushButton::clicked, this, &AdminWidget::refreshWarningTable);
    connect(m_warningExamCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &AdminWidget::refreshWarningTable);
    
    m_tabWidget->addTab(tab, QString::fromUtf8("警告记录"));
}

void AdminWidget::setupDataTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    
    QLabel *titleLabel = new QLabel(QString::fromUtf8("数据导出"));
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(titleLabel);
    
    QGroupBox *exportGroup = new QGroupBox(QString::fromUtf8("导出选项"));
    QVBoxLayout *exportLayout = new QVBoxLayout(exportGroup);
    
    QPushButton *exportAllBtn = new QPushButton(QString::fromUtf8("导出所有数据"));
    exportAllBtn->setStyleSheet("background-color: #4CAF50;");
    
    QPushButton *exportStudentsBtn = new QPushButton(QString::fromUtf8("导出考生信息"));
    
    QPushButton *exportExamsBtn = new QPushButton(QString::fromUtf8("导出考试信息"));
    
    QPushButton *exportWarningsBtn = new QPushButton(QString::fromUtf8("导出警告记录"));
    
    exportLayout->addWidget(exportAllBtn);
    exportLayout->addWidget(exportStudentsBtn);
    exportLayout->addWidget(exportExamsBtn);
    exportLayout->addWidget(exportWarningsBtn);
    
    layout->addWidget(exportGroup);
    
    layout->addStretch();
    
    connect(exportAllBtn, &QPushButton::clicked, this, &AdminWidget::onExportDataClicked);
    connect(exportStudentsBtn, &QPushButton::clicked, this, &AdminWidget::onExportStudentsClicked);
    connect(exportExamsBtn, &QPushButton::clicked, this, &AdminWidget::onExportExamsClicked);
    connect(exportWarningsBtn, &QPushButton::clicked, this, &AdminWidget::onExportAllWarningsClicked);
    
    m_tabWidget->addTab(tab, QString::fromUtf8("数据导出"));
}

void AdminWidget::refreshStudentTable()
{
    QVector<Student> students = DatabaseManager::instance().getAllStudents();
    
    m_studentTable->setRowCount(students.size());
    
    for (int i = 0; i < students.size(); ++i) {
        const Student &s = students[i];
        m_studentTable->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        m_studentTable->setItem(i, 1, new QTableWidgetItem(s.studentId));
        m_studentTable->setItem(i, 2, new QTableWidgetItem(s.name));
        m_studentTable->setItem(i, 3, new QTableWidgetItem(s.gender));
        m_studentTable->setItem(i, 4, new QTableWidgetItem(s.className));
    }
}

void AdminWidget::refreshExamTable()
{
    QVector<Exam> exams = DatabaseManager::instance().getAllExams();
    
    m_examTable->setRowCount(exams.size());
    
    m_warningExamCombo->clear();
    
    for (int i = 0; i < exams.size(); ++i) {
        const Exam &e = exams[i];
        m_examTable->setItem(i, 0, new QTableWidgetItem(QString::number(e.id)));
        m_examTable->setItem(i, 1, new QTableWidgetItem(e.name));
        m_examTable->setItem(i, 2, new QTableWidgetItem(e.subject));
        m_examTable->setItem(i, 3, new QTableWidgetItem(QString::number(e.duration)));
        m_examTable->setItem(i, 4, new QTableWidgetItem(QString::number(e.totalSeats)));
        m_examTable->setItem(i, 5, new QTableWidgetItem(e.startTime.toString("yyyy-MM-dd hh:mm")));
        
        QString statusStr;
        switch (e.status) {
        case 0: statusStr = QString::fromUtf8("未开始"); break;
        case 1: statusStr = QString::fromUtf8("进行中"); break;
        case 2: statusStr = QString::fromUtf8("已结束"); break;
        default: statusStr = QString::fromUtf8("未知"); break;
        }
        m_examTable->setItem(i, 6, new QTableWidgetItem(statusStr));
        
        m_warningExamCombo->addItem(QString("%1 - %2").arg(e.name).arg(e.subject), e.id);
    }
}

void AdminWidget::refreshWarningTable()
{
    int examId = m_warningExamCombo->currentData().toInt();
    if (examId <= 0) {
        m_warningTable->setRowCount(0);
        return;
    }
    
    QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(examId);
    
    m_warningTable->setRowCount(warnings.size());
    
    for (int i = 0; i < warnings.size(); ++i) {
        const QVariantMap &w = warnings[i];
        m_warningTable->setItem(i, 0, new QTableWidgetItem(w["student_id"].toString()));
        m_warningTable->setItem(i, 1, new QTableWidgetItem(w["student_name"].toString()));
        m_warningTable->setItem(i, 2, new QTableWidgetItem(w["warning_type"].toString()));
        m_warningTable->setItem(i, 3, new QTableWidgetItem(w["description"].toString()));
        m_warningTable->setItem(i, 4, new QTableWidgetItem(w["created_at"].toDateTime().toString("yyyy-MM-dd hh:mm:ss")));
    }
}

void AdminWidget::onAddStudentClicked()
{
    QString studentId = m_studentIdEdit->text().trimmed();
    QString name = m_studentNameEdit->text().trimmed();
    QString gender = m_studentGenderCombo->currentText();
    QString className = m_studentClassEdit->text().trimmed();
    
    if (studentId.isEmpty() || name.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("学号和姓名不能为空"));
        return;
    }
    
    Student student;
    student.studentId = studentId;
    student.name = name;
    student.gender = gender;
    student.className = className;
    
    if (DatabaseManager::instance().addStudent(student)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("考生添加成功"));
        m_studentIdEdit->clear();
        m_studentNameEdit->clear();
        m_studentClassEdit->clear();
        refreshStudentTable();
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("考生添加失败，可能学号已存在"));
    }
}

void AdminWidget::onDeleteStudentClicked()
{
    int row = m_studentTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请选择要删除的考生"));
        return;
    }
    
    QString studentId = m_studentTable->item(row, 1)->text();
    
    int ret = QMessageBox::question(this, QString::fromUtf8("确认"),
        QString::fromUtf8("确定删除考生 %1 吗？").arg(studentId),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        if (DatabaseManager::instance().deleteStudent(studentId)) {
            refreshStudentTable();
        }
    }
}

void AdminWidget::onImportStudentsClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        QString::fromUtf8("选择CSV文件"), "", "CSV Files (*.csv);;All Files (*.*)");
    
    if (fileName.isEmpty()) return;
    
    QVector<Student> students = ExcelExporter::importStudents(fileName);
    
    if (students.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("未读取到有效数据"));
        return;
    }
    
    int successCount = 0;
    int failCount = 0;
    
    for (const Student& s : students) {
        if (DatabaseManager::instance().addStudent(s)) {
            successCount++;
        } else {
            failCount++;
        }
    }
    
    QMessageBox::information(this, QString::fromUtf8("导入完成"),
        QString::fromUtf8("成功导入 %1 条，失败 %2 条").arg(successCount).arg(failCount));
    
    refreshStudentTable();
}

void AdminWidget::onExportStudentsClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        QString::fromUtf8("保存CSV文件"), "students.csv", "CSV Files (*.csv)");
    
    if (fileName.isEmpty()) return;
    
    QVector<Student> students = DatabaseManager::instance().getAllStudents();
    
    if (ExcelExporter::exportStudents(fileName, students)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("导出成功"));
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("导出失败"));
    }
}

void AdminWidget::onAddExamClicked()
{
    QString name = m_examNameEdit->text().trimmed();
    QString subject = m_examSubjectEdit->text().trimmed();
    
    if (name.isEmpty() || subject.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("考试名称和科目不能为空"));
        return;
    }
    
    Exam exam;
    exam.name = name;
    exam.subject = subject;
    exam.duration = m_examDurationSpin->value();
    exam.rows = m_examRowsSpin->value();
    exam.cols = m_examColsSpin->value();
    exam.totalSeats = exam.rows * exam.cols;
    exam.startTime = m_examStartTimeEdit->dateTime();
    exam.status = 0;
    
    if (DatabaseManager::instance().addExam(exam)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("考试创建成功"));
        m_examNameEdit->clear();
        m_examSubjectEdit->clear();
        refreshExamTable();
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("考试创建失败"));
    }
}

void AdminWidget::onDeleteExamClicked()
{
    int row = m_examTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请选择要删除的考试"));
        return;
    }
    
    int examId = m_examTable->item(row, 0)->text().toInt();
    
    int ret = QMessageBox::question(this, QString::fromUtf8("确认"),
        QString::fromUtf8("确定删除此考试吗？"),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        if (DatabaseManager::instance().deleteExam(examId)) {
            refreshExamTable();
        }
    }
}

void AdminWidget::onStartExamClicked()
{
    int row = m_examTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请选择要开始的考试"));
        return;
    }
    
    int examId = m_examTable->item(row, 0)->text().toInt();
    Exam exam = DatabaseManager::instance().getExam(examId);
    exam.status = 1;
    
    if (DatabaseManager::instance().updateExam(exam)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("考试已开始"));
        refreshExamTable();
    }
}

void AdminWidget::onEndExamClicked()
{
    int row = m_examTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请选择要结束的考试"));
        return;
    }
    
    int examId = m_examTable->item(row, 0)->text().toInt();
    Exam exam = DatabaseManager::instance().getExam(examId);
    exam.status = 2;
    
    if (DatabaseManager::instance().updateExam(exam)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("考试已结束"));
        refreshExamTable();
    }
}

void AdminWidget::onExportWarningsClicked()
{
    int examId = m_warningExamCombo->currentData().toInt();
    if (examId <= 0) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请选择考试"));
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this,
        QString::fromUtf8("保存CSV文件"), "warnings.csv", "CSV Files (*.csv)");
    
    if (fileName.isEmpty()) return;
    
    QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(examId);
    
    if (ExcelExporter::exportWarnings(fileName, warnings)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("导出成功"));
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("导出失败"));
    }
}

void AdminWidget::onClearWarningsClicked()
{
    int ret = QMessageBox::question(this, QString::fromUtf8("确认"),
        QString::fromUtf8("确定清空所有警告记录吗？此操作不可恢复！"),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        refreshWarningTable();
    }
}

void AdminWidget::onExportDataClicked()
{
    QString dirPath = QFileDialog::getExistingDirectory(this, QString::fromUtf8("选择保存目录"));
    
    if (dirPath.isEmpty()) return;
    
    QVector<Student> students = DatabaseManager::instance().getAllStudents();
    ExcelExporter::exportStudents(dirPath + "/students.csv", students);
    
    QVector<Exam> exams = DatabaseManager::instance().getAllExams();
    ExcelExporter::exportExams(dirPath + "/exams.csv", exams);
    
    for (const Exam &e : exams) {
        QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(e.id);
        if (!warnings.isEmpty()) {
            ExcelExporter::exportWarnings(dirPath + QString("/warnings_exam_%1.csv").arg(e.id), warnings);
        }
    }
    
    QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("数据导出完成"));
}

void AdminWidget::onExportExamsClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        QString::fromUtf8("保存CSV文件"), "exams.csv", "CSV Files (*.csv)");
    
    if (fileName.isEmpty()) return;
    
    QVector<Exam> exams = DatabaseManager::instance().getAllExams();
    
    if (ExcelExporter::exportExams(fileName, exams)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("导出成功"));
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("导出失败"));
    }
}

void AdminWidget::onExportAllWarningsClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        QString::fromUtf8("保存CSV文件"), "all_warnings.csv", "CSV Files (*.csv)");
    
    if (fileName.isEmpty()) return;
    
    QVector<Exam> exams = DatabaseManager::instance().getAllExams();
    QVector<QVariantMap> allWarnings;
    
    for (const Exam &e : exams) {
        QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(e.id);
        for (QVariantMap &w : warnings) {
            w["exam_id"] = e.id;
            allWarnings.append(w);
        }
    }
    
    if (ExcelExporter::exportWarnings(fileName, allWarnings)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("导出成功"));
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("导出失败"));
    }
}

void AdminWidget::onLogoutClicked()
{
    emit logoutRequested();
}
