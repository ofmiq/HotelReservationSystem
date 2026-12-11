#pragma once

#include <QByteArray>
#include <QString>

class User {
 private:
  unsigned int id = 0;
  QString username;
  QByteArray salt;
  QByteArray hashedPassword;

 public:
  User(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword)
      : id(id), username(username), salt(salt), hashedPassword(hashedPassword) {}

  // Getters
  unsigned int getId() const { return id; }
  QString getUsername() const { return username; }
  QByteArray getSalt() const { return salt; }
  QByteArray getHashedPassword() const { return hashedPassword; }

  // Setters
  void setId(const unsigned int id) { this->id = id; }
  void setUsername(const QString& username) { this->username = username; }
  void setSalt(const QByteArray& salt) { this->salt = salt; }
  void setHashedPassword(const QByteArray& hashedPassword) {
    this->hashedPassword = hashedPassword;
  }

  // Virtual methods
  virtual QString getRole() const = 0;
  virtual bool canManageReservations() const { return false; }
  virtual bool canManageUsers() const { return false; }
  virtual bool isVatExempt() const { return false; }

  virtual ~User() = default;
};

class Guest : public User {
 private:
  QString name;
  QString surname;
  QString address;

 public:
  Guest(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword, QString name,
        QString surname, QString address)
      : User(id, username, salt, hashedPassword), name(name), surname(surname), address(address) {}

  // Getters
  QString getName() const { return name; }
  QString getSurname() const { return surname; }
  QString getAddress() const { return address; }

  // Setters
  void setName(const QString& name) { this->name = name; }
  void setSurname(const QString& surname) { this->surname = surname; }
  void setAddress(const QString& address) { this->address = address; }
};

class PersonalGuest : public Guest {
 public:
  PersonalGuest(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword,
                QString name, QString surname, QString address)
      : Guest(id, username, salt, hashedPassword, name, surname, address) {}

  // Override
  QString getRole() const override { return "PersonalGuest"; }
};

class CompanyGuest : public Guest {
 private:
  QString companyName;
  bool isVat = false;

 public:
  CompanyGuest(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword,
               QString name, QString surname, QString address, QString companyName, bool isVat)
      : Guest(id, username, salt, hashedPassword, name, surname, address),
        companyName(companyName),
        isVat(isVat) {}

  // Getters
  QString getCompanyName() const { return companyName; }

  // Setters
  void setCompanyName(const QString& companyName) { this->companyName = companyName; }
  void setIsVat(bool isVat) { this->isVat = isVat; }

  // Override
  QString getRole() const override { return "CompanyGuest"; }
  bool isVatExempt() const override { return isVat; }
};

class Staff : public User {
 private:
  QString position;

 public:
  Staff(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword,
        QString position)
      : User(id, username, salt, hashedPassword), position(position) {}

  // Getters
  QString getPosition() const { return position; }

  // Setters
  void setPosition(const QString& position) { this->position = position; }

  // Override
  bool canManageReservations() const override { return true; }
};

class Receptionist : public Staff {
 public:
  Receptionist(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword)
      : Staff(id, username, salt, hashedPassword, "Receptionist") {}

  // Override
  QString getRole() const override { return "Receptionist"; }
};

class Admin : public Staff {
 public:
  Admin(unsigned int id, QString username, QByteArray salt, QByteArray hashedPassword)
      : Staff(id, username, salt, hashedPassword, "Admin") {}

  // Override
  QString getRole() const override { return "Admin"; }
  bool canManageUsers() const override { return true; }
};
