#include <QApplication>

#include "AuthService.h"
#include "LoginWindow.h"
#include "MainWindow.h"
#include "UserRepository.h"

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  UserRepository userRepository("data/users.csv");
  AuthService authService(userRepository);

  LoginWindow login(authService);
  login.show();

  MainWindow main(authService);

  QObject::connect(&login, &LoginWindow::loginSucceeded, [&]() {
    login.hide();
    main.show();
  });

  return app.exec();
}
