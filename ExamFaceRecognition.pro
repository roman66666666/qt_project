QT       += core gui widgets sql network multimedia multimediawidgets concurrent

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = ExamFaceRecognition
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/database/databasemanager.cpp \
    src/face/facerecognizer.cpp \
    src/face/facecapturethread.cpp \
    src/models/student.cpp \
    src/models/exam.cpp \
    src/ui/loginwidget.cpp \
    src/ui/seatwidget.cpp \
    src/ui/examwidget.cpp \
    src/ui/adminwidget.cpp \
    src/ui/monitorwidget.cpp \
    src/web/webserver.cpp \
    src/web/httprequest.cpp \
    src/web/httpresponse.cpp \
    src/utils/excelexporter.cpp \
    src/utils/speechengine.cpp \
    src/utils/logger.cpp

HEADERS += \
    src/mainwindow.h \
    src/database/databasemanager.h \
    src/face/facerecognizer.h \
    src/face/facecapturethread.h \
    src/models/student.h \
    src/models/exam.h \
    src/ui/loginwidget.h \
    src/ui/seatwidget.h \
    src/ui/examwidget.h \
    src/ui/adminwidget.h \
    src/ui/monitorwidget.h \
    src/web/webserver.h \
    src/web/httprequest.h \
    src/web/httpresponse.h \
    src/utils/excelexporter.h \
    src/utils/speechengine.h \
    src/utils/logger.h

INCLUDEPATH += $$PWD/src

win32 {
    OPENCV_PATH = C:\OpenCV-MinGW-Build-OpenCV-4.5.5-x64
    INCLUDEPATH += $$OPENCV_PATH/include
    LIBS += -L$$OPENCV_PATH/x64/mingw/lib \
            -lopencv_core455 \
            -lopencv_imgproc455 \
            -lopencv_highgui455 \
            -lopencv_videoio455 \
            -lopencv_objdetect455 \
            -lopencv_imgcodecs455
    LIBS += -lole32 -loleaut32
}

unix {
    CONFIG += link_pkgconfig
    PKGCONFIG += opencv4
}

RESOURCES += resources.qrc
