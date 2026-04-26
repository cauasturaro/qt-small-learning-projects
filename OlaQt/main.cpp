#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QDebug>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Memória e Sinais");
    window.resize(300, 200);

    QPushButton *button = new QPushButton("Me clique!", &window);
    button->setGeometry(100, 80, 100, 30);

    QObject::connect(button, &QPushButton::clicked, []() {
        qDebug() << "Sinal funcionando";
    });

    window.show();
    return app.exec();
}