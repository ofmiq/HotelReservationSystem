#include "MainWindow.h"

#include "ui_MainWindow.h"

MainWindow::MainWindow(AuthService& authService, QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), authService(authService) {
  ui->setupUi(this);
}

MainWindow::~MainWindow() { delete ui; }
