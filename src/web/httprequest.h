#ifndef HTTPREQUEST_H
#define HTTPREQUEST_H

#include <QString>
#include <QByteArray>
#include <QMap>

class HttpRequest
{
public:
    HttpRequest();
    static HttpRequest parse(const QByteArray& data);
    QString method() const;
    QString path() const;
    QString query() const;
    QString version() const;
    QString header(const QString& name) const;
    QMap<QString, QString> headers() const;
    QByteArray body() const;
    bool isValid() const;

private:
    QString m_method;
    QString m_path;
    QString m_query;
    QString m_version;
    QMap<QString, QString> m_headers;
    QByteArray m_body;
    bool m_valid;
};

#endif
