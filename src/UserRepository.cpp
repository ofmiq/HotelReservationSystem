#include "UserRepository.h"

#include <QFile>
#include <QSaveFile>
#include <QTextStream>
#include <memory>

#include "PasswordHasher.h"
#include "User.h"

QStringList UserRepository::readAllLinesFromCsv() const {
  QFile file(filePath);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return {};
  }

  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  QStringList lines;
  while (!in.atEnd()) {
    QString line = in.readLine();
    if (line.trimmed().isEmpty()) {
      continue;
    }
    lines.push_back(line);
  }

  return lines;
}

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

bool UserRepository::saveAllUsersToCsv() const {
  QStringList lines;
  lines.reserve(allUsers.size() + 1);
  lines.append("id,role,username,salt,hashedPassword,name,surname,address,companyName,isVat");

  for (size_t i = 0; i < allUsers.size(); ++i) {
    if (!allUsers[i]) {
      continue;
    }
    QString row = serializeUserToRow(*allUsers[i]);
    if (!row.isEmpty()) {
      lines.append(row);
    }
  }

  return writeAllLines(lines);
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

std::unique_ptr<User> UserRepository::createUserFromFields(const QStringList& fields) const {
  if (fields.size() < 5) {
    return nullptr;
  }

  bool ok = false;
  unsigned int id = fields.at(0).trimmed().toUInt(&ok);
  if (id == 0 || !ok) {
    return nullptr;
  }

  QString role = fields.at(1).trimmed();
  if (role.isEmpty()) {
    return nullptr;
  }

  QString username = fields.at(2).trimmed();
  if (username.isEmpty()) {
    return nullptr;
  }

  QByteArray salt = QByteArray::fromHex(fields.at(3).trimmed().toLatin1());
  if (salt.isEmpty()) {
    return nullptr;
  }

  QByteArray hashedPassword = QByteArray::fromHex(fields.at(4).trimmed().toLatin1());
  if (hashedPassword.isEmpty()) {
    return nullptr;
  }

  if (role == "admin") {
    return std::make_unique<Admin>(id, username, salt, hashedPassword);
  }

  if (role == "receptionist") {
    return std::make_unique<Receptionist>(id, username, salt, hashedPassword);
  }

  if (role == "person") {
    if (fields.size() < 8) {
      return nullptr;
    }

    QString name = fields.at(5).trimmed();
    if (name.isEmpty()) {
      return nullptr;
    }

    QString surname = fields.at(6).trimmed();
    if (surname.isEmpty()) {
      return nullptr;
    }

    QString address = fields.at(7).trimmed();
    if (address.isEmpty()) {
      return nullptr;
    }

    return std::make_unique<PersonalGuest>(id, username, salt, hashedPassword, name, surname,
                                           address);
  }

  if (role == "company") {
    if (fields.size() < 10) {
      return nullptr;
    }

    QString name = fields.at(5).trimmed();
    if (name.isEmpty()) {
      return nullptr;
    }

    QString surname = fields.at(6).trimmed();
    if (surname.isEmpty()) {
      return nullptr;
    }

    QString address = fields.at(7).trimmed();
    if (address.isEmpty()) {
      return nullptr;
    }

    QString companyName = fields.at(8).trimmed();
    if (companyName.isEmpty()) {
      return nullptr;
    }

    bool isVat = (fields.at(9).trimmed() == "true");

    return std::make_unique<CompanyGuest>(id, username, salt, hashedPassword, name, surname,
                                          address, companyName, isVat);
  }

  return nullptr;
}

QString UserRepository::serializeUserToRow(const User& user) const {
  QString id = QString::number(user.getId());
  QString username = preprocessCsvField(user.getUsername());
  QString salt = preprocessCsvField(QString::fromLatin1(user.getSalt().toHex()));
  QString hashedPassword =
      preprocessCsvField(QString::fromLatin1(user.getHashedPassword().toHex()));

  QString role;
  QString name;
  QString surname;
  QString address;
  QString companyName;
  QString isVat;

  if (const PersonalGuest* person = dynamic_cast<const PersonalGuest*>(&user)) {
    role = "person";
    name = preprocessCsvField(person->getName());
    surname = preprocessCsvField(person->getSurname());
    address = preprocessCsvField(person->getAddress());
  } else if (const CompanyGuest* company = dynamic_cast<const CompanyGuest*>(&user)) {
    role = "company";
    name = preprocessCsvField(company->getName());
    surname = preprocessCsvField(company->getSurname());
    address = preprocessCsvField(company->getAddress());
    companyName = preprocessCsvField(company->getCompanyName());
    isVat = company->isVatExempt() ? "true" : "false";
  } else if (dynamic_cast<const Receptionist*>(&user)) {
    role = "receptionist";
  } else if (dynamic_cast<const Admin*>(&user)) {
    role = "admin";
  } else {
    return "";
  }

  QStringList str = {id,   role,    username, salt,        hashedPassword,
                     name, surname, address,  companyName, isVat};

  return str.join(',');
}

std::unique_ptr<User> UserRepository::findUserByUsername(const QString& username) const {
  if (allUsersLoaded) {
    for (const std::unique_ptr<User>& user : allUsers) {
      if (user && user->getUsername() == username) {
        return createUserFromFields(parseCsvLine(serializeUserToRow(*user)));
      }
    }
    return nullptr;
  }

  QSaveFile file(filePath);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return nullptr;
  }

  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  bool isHeader = true;

  while (!in.atEnd()) {
    QString line = in.readLine();
    if (line.trimmed().isEmpty()) {
      continue;
    }

    if (isHeader) {
      isHeader = false;
      continue;
    }

    QStringList fields = parseCsvLine(line);
    if (fields.size() > 2 && fields.at(2) == username) {
      return createUserFromFields(fields);
    }
  }

  return nullptr;
}

unsigned int UserRepository::nextUserIdFromCsv() const {
  unsigned int maxId = 0;

  if (allUsersLoaded) {
    for (const std::unique_ptr<User>& user : allUsers) {
      if (user) {
        maxId = std::max(maxId, user->getId());
      }
    }
    return maxId + 1;
  }

  QFile file(filePath);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return 1;
  }

  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  bool isHeader = true;
  while (!in.atEnd()) {
    QString line = in.readLine();
    if (line.trimmed().isEmpty()) {
      continue;
    }

    if (isHeader) {
      isHeader = false;
      continue;
    }

    QStringList fields = parseCsvLine(line);
    if (fields.isEmpty()) {
      continue;
    }

    bool ok = false;
    unsigned int idTemp = fields.at(0).trimmed().toUInt(&ok);
    if (ok) {
      maxId = std::max(maxId, idTemp);
    }
  }

  return maxId + 1;
}

bool UserRepository::isUsernameTakenInCsv(const QString& username) const {
  bool isTaken = false;

  if (allUsersLoaded) {
    for (const std::unique_ptr<User>& user : allUsers) {
      if (user && user->getUsername() == username) {
        return true;
      }
    }
    return false;
  }

  QFile file(filePath);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return false;
  }

  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  bool isHeader = true;
  while (!in.atEnd()) {
    QString line = in.readLine();
    if (line.trimmed().isEmpty()) {
      continue;
    }

    if (isHeader) {
      isHeader = false;
      continue;
    }

    QStringList fields = parseCsvLine(line);
    if (fields.size() < 3) {
      continue;
    }

    if (fields.at(2).trimmed() == username) {
      return true;
    }
  }

  return false;
}

void UserRepository::clearAllUsers() {
  allUsers.clear();
  allUsersLoaded = false;
}

bool UserRepository::loadAllUsers() {
  QFile file(filePath);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    return false;
  }

  clearAllUsers();

  QTextStream in(&file);
  in.setEncoding(QStringConverter::Utf8);

  bool isHeader = true;
  while (!in.atEnd()) {
    QString line = in.readLine();
    if (line.trimmed().isEmpty()) {
      continue;
    }

    if (isHeader) {
      isHeader = false;
      continue;
    }

    QStringList fields = parseCsvLine(line);

    if (std::unique_ptr<User> user = createUserFromFields(fields)) {
      allUsers.push_back(std::move(user));
    }
  }

  allUsersLoaded = true;
  return true;
}

bool UserRepository::addUser(std::unique_ptr<User> user) {
  if (!user) {
    return false;
  }

  if (isUsernameTakenInCsv(user->getUsername())) {
    return false;
  }

  unsigned int id = nextUserIdFromCsv();
  user->setId(id);

  if (allUsersLoaded) {
    allUsers.push_back(std::move(user));
    return saveAllUsersToCsv();
  }

  QStringList lines = readAllLinesFromCsv();
  if (lines.isEmpty()) {
    lines.append("id,role,username,salt,hashedPassword,name,surname,address,companyName,isVat");
  }

  lines.append(serializeUserToRow(*user));
  return writeAllLines(lines);
}

bool UserRepository::updateUser(const User& updatedUser) {
  unsigned int targetId = updatedUser.getId();
  if (targetId == 0) {
    return false;
  }

  if (allUsersLoaded) {
    for (std::unique_ptr<User>& user : allUsers) {
      if (user && user->getId() == targetId) {
        std::unique_ptr<User> replacement =
            createUserFromFields(parseCsvLine(serializeUserToRow(updatedUser)));
        if (!replacement) {
          return false;
        }
        user = std::move(replacement);
        return saveAllUsersToCsv();
      }
    }
    return false;
  }

  QStringList lines = readAllLinesFromCsv();
  if (lines.isEmpty()) {
    return false;
  }

  bool found = false;
  for (int i = 1; i < lines.size(); ++i) {
    if (lines.at(i).trimmed().isEmpty()) {
      continue;
    }

    QStringList fields = parseCsvLine(lines.at(i));

    bool ok = false;
    unsigned int id = fields.at(0).trimmed().toUInt(&ok);
    if (ok && id == targetId) {
      lines[i] = serializeUserToRow(updatedUser);
      found = true;
      break;
    }
  }

  if (!found) {
    return false;
  }

  return writeAllLines(lines);
}

bool UserRepository::removeUserById(unsigned int id) {
  if (id == 0) {
    return false;
  }

  if (allUsersLoaded) {
    bool removed = false;
    for (std::vector<std::unique_ptr<User>>::iterator it = allUsers.begin();
         it != allUsers.end();) {
      if (*it && (*it)->getId() == id) {
        it = allUsers.erase(it);
        removed = true;
      } else {
        ++it;
      }
    }
    if (!removed) {
      return false;
    }
    return saveAllUsersToCsv();
  }

  QStringList lines = readAllLinesFromCsv();
  if (lines.isEmpty()) {
    return false;
  }

  QStringList updatedLines;
  updatedLines.reserve(lines.size());
  updatedLines.append(lines.first());

  bool removed = false;
  for (int i = 1; i < lines.size(); ++i) {
    if (lines.at(i).trimmed().isEmpty()) {
      continue;
    }

    QStringList fields = parseCsvLine(lines.at(i));

    bool ok = false;
    unsigned int rowId = fields.at(0).trimmed().toUInt(&ok);
    if (ok && rowId == id) {
      removed = true;
      continue;
    }

    updatedLines.append(lines.at(i));
  }

  if (!removed) {
    return false;
  }

  return writeAllLines(updatedLines);
}
