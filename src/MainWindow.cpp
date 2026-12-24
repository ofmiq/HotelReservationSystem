#include "MainWindow.h"

#include "ui_MainWindow.h"

MainWindow::MainWindow(AuthService& authService, QWidget* parent)
    : QMainWindow(parent), authService(authService), ui(new Ui::MainWindow) {
  ui->setupUi(this);
}

MainWindow::~MainWindow() { delete ui; }
