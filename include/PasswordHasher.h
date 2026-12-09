#pragma once

#include <QByteArray>
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QString>

QByteArray hashPassword(const QString& password, QByteArray& saltOut);
bool verifyPassword(const QString& password, const QByteArray& salt, const QByteArray& storedHash);
