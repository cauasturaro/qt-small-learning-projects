#include "mainwindow.h"

#include <QApplication>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QFont>
#include <vector>
#include <QString>

// Função que aplica o algoritmo de redução de vetores
double calculateResult(QString equation) {
    std::vector<double> numbers;
    std::vector<QString> ops;

    // Transforma a string em números e operadores
    equation.replace(",", ".");
    QString currentNumber = "";

    for (int i = 0; i < equation.length(); ++i) {
        QChar c = equation[i];

        if (c.isDigit() || c == '.' || (c == '-' && currentNumber.isEmpty())) {
            currentNumber.append(c);
        }
        else if (c == '%') {
            if (!currentNumber.isEmpty()) {
                double val = currentNumber.toDouble();

                // Se a operação anterior for soma ou subtração, a % é sobre o número anterior
                // 100 + 20% -> calcula 20% de 100 (que é 20)
                if (!ops.empty() && (ops.back() == "+" || ops.back() == "-")) {
                    val = numbers.back() * (val / 100.0);
                } else {
                    // Se for multiplicação/divisão ou estiver sozinho, só divide por 100
                    // 50 x 20% -> 50 x 0.2
                    val = val / 100.0;
                }

                // O '%' fecha o número, então já empurra para o vetor de números finalizados
                numbers.push_back(val);
                currentNumber = "";
            }
        }
        // -----------------------------------------------------------
        else {
            if (!currentNumber.isEmpty()) {
                numbers.push_back(currentNumber.toDouble());
                currentNumber = "";
            }
            ops.push_back(QString(c));
        }
    }

    if (!currentNumber.isEmpty()) {
        numbers.push_back(currentNumber.toDouble());
    }

    if (numbers.empty()) return 0.0;

    // ORDEM DE PRIORIDADE (Multiplicação e Divisão)
    for (size_t i = 0; i < ops.size(); ) {
        if (ops[i] == "x" || ops[i] == "/") {
            double left = numbers[i];
            double right = numbers[i+1];
            double res = (ops[i] == "x") ? (left * right) : (left / right);

            numbers[i] = res;
            numbers.erase(numbers.begin() + i + 1);
            ops.erase(ops.begin() + i);
        } else {
            i++;
        }
    }

    // SOMA E SUBTRAÇÃO
    for (size_t i = 0; i < ops.size(); ) {
        if (ops[i] == "+" || ops[i] == "-") {
            double left = numbers[i];
            double right = numbers[i+1];
            double res = (ops[i] == "+") ? (left + right) : (left - right);

            numbers[i] = res;
            numbers.erase(numbers.begin() + i + 1);
            ops.erase(ops.begin() + i);
        } else {
            i++;
        }
    }

    return numbers[0];
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    w.setWindowTitle("X Calculator");
    w.resize(300, 500);
    QWidget *centralWidget = new QWidget();
    w.setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    centralWidget->setLayout(mainLayout);

    QTextEdit *history = new QTextEdit("");
    history->setReadOnly(true);
    history->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    history->setAlignment(Qt::AlignRight | Qt::AlignBottom);
    QFont historyFont = history->font();
    historyFont.setPointSize(24);
    history->setFont(historyFont);
    history->setStyleSheet("QTextEdit { border: none; background: transparent; padding: 10px; }");

    QLineEdit *result = new QLineEdit("");

    result->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    result->setMinimumHeight(60);
    result->setAlignment(Qt::AlignLeft | Qt::AlignBottom);
    QFont font = result->font();
    font.setPointSize(24);
    result->setFont(font);
    result->setStyleSheet("QLineEdit { padding: 10px; }");
    result->setReadOnly(true);

    QGridLayout *gridLayout = new QGridLayout();

    // Função para adicionar números
    auto addNum = [result](QString num) {
        result->setText(result->text() + num);
    };

    // Função para adicionar operadores
    auto addOp = [result](QString op) {
        QString text = result->text();

        // Se o visor estiver vazio
        if (text.isEmpty()) {
            if (op == "-") {
                result->setText("-");
            }
            return;
        }

        QChar lastChar = text.back();

        if (QString("+-x/").contains(lastChar)) {
            text.chop(1);
        }

        result->setText(text + op);
    };

    // --- PRIMEIRA LINHA ---
    QPushButton *fullClean = new QPushButton("C");
    QObject::connect(fullClean, &QPushButton::clicked, result, [result, history]() {
        result->setText("");
        history->setText("");
    });

    QPushButton *clean = new QPushButton("⌫");
    QObject::connect(clean, &QPushButton::clicked, result, [result]() {
        QString currentText = result->text();
        currentText.chop(1);
        result->setText(currentText);
    });

    QPushButton *percentage = new QPushButton("%");
    QObject::connect(percentage, &QPushButton::clicked, result, [result]() {
        QString text = result->text();

        // Só adiciona o símbolo '%' se o visor não estiver vazio
        // e se o último caractere digitado for um número
        if (!text.isEmpty() && text.back().isDigit()) {
            result->setText(text + "%");
        }
    });

    QPushButton *divided = new QPushButton("/");
    QObject::connect(divided, &QPushButton::clicked, result, [addOp]() { addOp("/"); });

    // --- SEGUNDA LINHA ---
    QPushButton *seven = new QPushButton("7");
    QObject::connect(seven, &QPushButton::clicked, result, [addNum]() { addNum("7"); });

    QPushButton *eight = new QPushButton("8");
    QObject::connect(eight, &QPushButton::clicked, result, [addNum]() { addNum("8"); });

    QPushButton *nine = new QPushButton("9");
    QObject::connect(nine, &QPushButton::clicked, result, [addNum]() { addNum("9"); });

    QPushButton *times = new QPushButton("x");
    QObject::connect(times, &QPushButton::clicked, result, [addOp]() { addOp("x"); });

    // --- TERCEIRA LINHA ---
    QPushButton *four = new QPushButton("4");
    QObject::connect(four, &QPushButton::clicked, result, [addNum]() { addNum("4"); });

    QPushButton *five = new QPushButton("5");
    QObject::connect(five, &QPushButton::clicked, result, [addNum]() { addNum("5"); });

    QPushButton *six = new QPushButton("6");
    QObject::connect(six, &QPushButton::clicked, result, [addNum]() { addNum("6"); });

    QPushButton *minus = new QPushButton("-");
    QObject::connect(minus, &QPushButton::clicked, result, [addOp]() { addOp("-"); });

    // --- QUARTA LINHA ---
    QPushButton *one = new QPushButton("1");
    QObject::connect(one, &QPushButton::clicked, result, [addNum]() { addNum("1"); });

    QPushButton *two = new QPushButton("2");
    QObject::connect(two, &QPushButton::clicked, result, [addNum]() { addNum("2"); });

    QPushButton *three = new QPushButton("3");
    QObject::connect(three, &QPushButton::clicked, result, [addNum]() { addNum("3"); });

    QPushButton *plus = new QPushButton("+");
    QObject::connect(plus, &QPushButton::clicked, result, [addOp]() { addOp("+"); });

    // --- QUINTA LINHA ---
    QPushButton *changeSignal = new QPushButton("+/-");
    QObject::connect(changeSignal, &QPushButton::clicked, result, [result]() {
        QString text = result->text();
        if(text.isEmpty()) {
            result->setText("-");
        } else if (text.startsWith("-")) {
            text.remove(0, 1);
            result->setText(text);
        } else {
            result->setText("-" + text);
        }
    });

    QPushButton *zero = new QPushButton("0");
    QObject::connect(zero, &QPushButton::clicked, result, [addNum]() { addNum("0"); });

    QPushButton *comma = new QPushButton(",");
    QObject::connect(comma, &QPushButton::clicked, result, [result]() {
        // para evitar vírgulas duplas no final
        if (!result->text().endsWith(",")) result->setText(result->text() + ",");
    });

    // --- BOTÃO DE IGUAL ---
    QPushButton *equals = new QPushButton("=");
    QObject::connect(equals, &QPushButton::clicked, result, [result, history]() {
        QString text = result->text();
        if (text.isEmpty()) return;

        // Remove operador final ("75+")
        if (QString("+-x/").contains(text.back())) {
            text.chop(1);
        }

        double finalResult = calculateResult(text);

        QString resultStr = QString::number(finalResult, 'g', 10).replace(".", ",");

        history->append(text + " = " + resultStr);
        history->setAlignment(Qt::AlignRight);

        // Transforma resultado de volta para string, limitando casas decimais e trocando . por ,
        result->setText(resultStr);
    });

    // --- Layout setup ---
    mainLayout->addWidget(history);
    mainLayout->addWidget(result);
    mainLayout->addLayout(gridLayout);

    gridLayout->addWidget(fullClean, 0,  0);
    gridLayout->addWidget(percentage, 0,  1);
    gridLayout->addWidget(clean, 0,  2);
    gridLayout->addWidget(divided, 0,  3);

    gridLayout->addWidget(seven, 1, 0);
    gridLayout->addWidget(eight, 1, 1);
    gridLayout->addWidget(nine,  1, 2);
    gridLayout->addWidget(times, 1,  3);

    gridLayout->addWidget(four, 2, 0);
    gridLayout->addWidget(five, 2, 1);
    gridLayout->addWidget(six,  2, 2);
    gridLayout->addWidget(minus, 2,  3);

    gridLayout->addWidget(one, 3, 0);
    gridLayout->addWidget(two, 3, 1);
    gridLayout->addWidget(three,  3, 2);
    gridLayout->addWidget(plus, 3,  3);

    gridLayout->addWidget(changeSignal, 4,  0);
    gridLayout->addWidget(zero, 4,  1);
    gridLayout->addWidget(comma, 4,  2);
    gridLayout->addWidget(equals, 4,  3);

    for (int i = 0; i < gridLayout->count(); ++i) {
        QWidget *widget = gridLayout->itemAt(i)->widget();
        if (widget) {
            int currentHeight = widget->sizeHint().height();
            widget->setMinimumHeight(currentHeight * 1.25);
            widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        }
    }

    w.show();
    return a.exec();
}