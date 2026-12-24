#pragma once

#include <QDialog>

#include "AuthService.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class LoginWindow;
}
QT_END_NAMESPACE

class LoginWindow : public QDialog {
  Q_OBJECT

 public:
  explicit LoginWindow(AuthService& authService, QWidget* parent = nullptr);
  ~LoginWindow() override;

 signals:
  void loginSucceeded();
  void registerRequested();

 private slots:
  void onLoginClicked();
  void onRegisterClicked();
  void onTogglePasswordClicked(bool checked);

 private:
  Ui::LoginWindow* ui;
  AuthService& authService;
};
