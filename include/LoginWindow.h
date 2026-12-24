#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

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

 private slots:
  void onLoginClicked();

 private:
  Ui::LoginWindow* ui;
  AuthService& authService;
};

#endif  // LOGINWINDOW_H
