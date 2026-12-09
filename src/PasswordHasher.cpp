#include "PasswordHasher.h"

QByteArray hashPassword(const QString& password, QByteArray& saltOut) {
  quint64 salt = QRandomGenerator::system()->generate64();

  saltOut.resize(sizeof(salt));
  memcpy(saltOut.data(), &salt, sizeof(salt));

  QCryptographicHash hash(QCryptographicHash::Sha256);

  hash.addData(saltOut);
  hash.addData(password.toUtf8());

  return hash.result();
}

bool verifyPassword(const QString& password, const QByteArray& salt, const QByteArray& storedHash) {
  QCryptographicHash hash(QCryptographicHash::Sha256);

  hash.addData(salt);
  hash.addData(password.toUtf8());

  return hash.result() == storedHash;
}
