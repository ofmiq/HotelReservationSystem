#include <QApplication>

#include "AuthService.h"
#include "LoginWindow.h"
#include "UserRepository.h"

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  UserRepository userRepository("data/users.csv");
  AuthService authService(userRepository);

  LoginWindow login(authService);
  login.show();

  QObject::connect(&login, &LoginWindow::loginSucceeded, []() { qDebug() << "success"; });

  return app.exec();
}
