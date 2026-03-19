#include "httpresponse.h"

HttpResponse::HttpResponse(int statusCode, const QByteArray& body)
    : m_statusCode(statusCode), m_body(body)
{
    m_headers["Content-Type"] = "application/json; charset=utf-8";
    m_headers["Server"] = "ExamFaceRecognition/1.0";
    m_headers["Connection"] = "close";
}

void HttpResponse::setStatusCode(int code)
{
    m_statusCode = code;
}

void HttpResponse::setBody(const QByteArray& body)
{
    m_body = body;
}

void HttpResponse::setHeader(const QString& name, const QString& value)
{
    m_headers[name] = value;
}

void HttpResponse::setContentType(const QString& type)
{
    m_headers["Content-Type"] = type;
}

int HttpResponse::statusCode() const
{
    return m_statusCode;
}

QByteArray HttpResponse::body() const
{
    return m_body;
}

QString HttpResponse::header(const QString& name) const
{
    return m_headers.value(name);
}

QByteArray HttpResponse::toByteArray() const
{
    QByteArray response;
    response.append("HTTP/1.1 ");
    response.append(QString::number(m_statusCode).toUtf8());
    response.append(" ");
    response.append(statusText(m_statusCode).toUtf8());
    response.append("\r\n");
    QMap<QString, QString> headers = m_headers;
    headers["Content-Length"] = QString::number(m_body.size());
    for (auto it = headers.begin(); it != headers.end(); ++it) {
        response.append(it.key().toUtf8());
        response.append(": ");
        response.append(it.value().toUtf8());
        response.append("\r\n");
    }
    response.append("\r\n");
    response.append(m_body);
    return response;
}

QString HttpResponse::statusText(int code)
{
    switch (code) {
        case 200: return "OK";
        case 201: return "Created";
        case 204: return "No Content";
        case 400: return "Bad Request";
        case 401: return "Unauthorized";
        case 403: return "Forbidden";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 500: return "Internal Server Error";
        default: return "Unknown";
    }
}
