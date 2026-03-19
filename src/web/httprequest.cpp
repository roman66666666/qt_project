#include "httprequest.h"
#include <QStringList>

HttpRequest::HttpRequest() : m_valid(false)
{
}

HttpRequest HttpRequest::parse(const QByteArray& data)
{
    HttpRequest request;
    QString text = QString::fromUtf8(data);
    QStringList lines = text.split("\r\n");
    if (lines.isEmpty()) {
        return request;
    }
    QStringList requestLine = lines[0].split(' ');
    if (requestLine.size() < 3) {
        return request;
    }
    request.m_method = requestLine[0];
    QString fullPath = requestLine[1];
    int queryIndex = fullPath.indexOf('?');
    if (queryIndex >= 0) {
        request.m_path = fullPath.left(queryIndex);
        request.m_query = fullPath.mid(queryIndex + 1);
    } else {
        request.m_path = fullPath;
    }
    request.m_version = requestLine[2];
    int i = 1;
    while (i < lines.size() && !lines[i].isEmpty()) {
        int colonIndex = lines[i].indexOf(':');
        if (colonIndex > 0) {
            QString name = lines[i].left(colonIndex).trimmed();
            QString value = lines[i].mid(colonIndex + 1).trimmed();
            request.m_headers[name.toLower()] = value;
        }
        i++;
    }
    if (i < lines.size() - 1) {
        i++;
        QString bodyStr;
        while (i < lines.size()) {
            bodyStr += lines[i];
            if (i < lines.size() - 1) bodyStr += "\r\n";
            i++;
        }
        request.m_body = bodyStr.toUtf8();
    }
    request.m_valid = true;
    return request;
}

QString HttpRequest::method() const
{
    return m_method;
}

QString HttpRequest::path() const
{
    return m_path;
}

QString HttpRequest::query() const
{
    return m_query;
}

QString HttpRequest::version() const
{
    return m_version;
}

QString HttpRequest::header(const QString& name) const
{
    return m_headers.value(name.toLower());
}

QMap<QString, QString> HttpRequest::headers() const
{
    return m_headers;
}

QByteArray HttpRequest::body() const
{
    return m_body;
}

bool HttpRequest::isValid() const
{
    return m_valid;
}
