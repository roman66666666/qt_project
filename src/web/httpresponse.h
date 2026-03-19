#ifndef HTTPRESPONSE_H
#define HTTPRESPONSE_H

#include <QString>
#include <QByteArray>
#include <QMap>

class HttpResponse
{
public:
    HttpResponse(int statusCode = 200, const QByteArray& body = QByteArray());
    void setStatusCode(int code);
    void setBody(const QByteArray& body);
    void setHeader(const QString& name, const QString& value);
    void setContentType(const QString& type);
    int statusCode() const;
    QByteArray body() const;
    QString header(const QString& name) const;
    QByteArray toByteArray() const;
    static QString statusText(int code);

private:
    int m_statusCode;
    QByteArray m_body;
    QMap<QString, QString> m_headers;
};

#endif
