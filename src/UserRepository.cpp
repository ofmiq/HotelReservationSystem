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

QStringList UserRepository::parseCsvLine(const QString& line) const {
  QStringList fields;
  QString current;
  bool inQuotes = false;

  for (int i = 0; i < line.size(); ++i) {
    QChar ch = line.at(i);

    if (inQuotes) {
      if (ch == '"') {
        if (i + 1 < line.size() && line.at(i + 1) == '"') {
          current.append('"');
          ++i;
        } else {
          inQuotes = false;
        }
      } else {
        current.append(ch);
      }
    } else {
      if (ch == '"') {
        inQuotes = true;
      } else if (ch == ',') {
        fields.append(current);
        current.clear();
      } else {
        current.append(ch);
      }
    }
  }

  fields.append(current);
  return fields;
}

QString UserRepository::preprocessCsvField(const QString& field) const {
  QString preprocessed = field;

  preprocessed.replace('"', "\"\"");

  bool needsQuotes = field.contains(',') || field.contains('\n');

  if (needsQuotes) {
    return '"' + preprocessed + '"';
  }

  return preprocessed;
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
