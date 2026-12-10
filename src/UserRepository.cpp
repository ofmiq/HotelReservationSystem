#include "UserRepository.h"

#include <qglobal.h>

#include <QFile>
#include <QSaveFile>
#include <QTextStream>

#include "PasswordHasher.h"

bool UserRepository::writeAllLines(const QStringList& lines) const {
  QSaveFile file(filePath);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return false;
  }

  QTextStream out(&file);
  out.setEncoding(QStringConverter::Utf8);

  for (const QString& str : lines) {
    out << str << '\n';
  }

  out.flush();
  return file.commit();
}

void UserRepository::ensureFileExists() {
  QFile file(filePath);

  // if file exists and file is filled - exit
  if (file.exists() && file.size() > 0) {
    return;
  }

  seedDefaultAdmin();
}

void UserRepository::seedDefaultAdmin() {
  QByteArray salt;
  QByteArray hash = hashPassword("qwerty1234", salt);

  const QString header =
      "id,role,username,salt,hashedPassword,name,surname,address,companyName,isVat";
  const QString adminRow =
      QString("1,admin,admin,%1,%2,,,,,")
          .arg(QString::fromLatin1(salt.toHex()), QString::fromLatin1(hash.toHex()));

  QStringList lines = {header, adminRow};
  writeAllLines(lines);
}
