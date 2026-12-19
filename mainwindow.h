#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QListWidgetItem>
#include <QDebug>
#include <cstring>
#include <vector>
#include <string>
#include <map>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

struct Token {
    int id;
    std::string lexema;
    std::string gramema;
};

enum ErrorCode {
    ERROR_NUMERO_INVALIDO = 500,
    ERROR_IDENTIFICADOR_INVALIDO = 501,
    ERROR_CARACTER_NO_RECONOCIDO = 502,
    ERROR_COMENTARIO_NO_CERRADO = 503,
    ERROR_PUNTO_INICIO_NUMERO = 504,
    ERROR_OPERADOR_INVALIDO = 505,
    ERROR_SECUENCIA_ESCAPE_INVALIDA = 506,
    ERROR_STRING_NO_CERRADO = 507
};

struct Error {
    int code;
    std::string message;
    std::string lexema;
};


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnAbrir_clicked();
    void on_btnLimpiar_clicked();
    void on_btnAnalizar_clicked();
    void on_btnGuardar_clicked();
    void on_btnSalir_clicked();

private:
    Ui::MainWindow *ui;

    // Matrices de transición para los autómatas
    int M_numeros[10][10];  // Matriz para números
    int M_operadores[35][30]; // Matriz para operadores
    int M_identificadores[3][5]; // Matriz para identificadores y palabras reservadas
    int M_caracteres[20][5]; // Matriz para caracteres y strings

    // Mapa de palabras reservadas
    std::map<std::string, int> palabrasReservadas;

    // Funciones del analizador léxico
    void inicializarMatrices();
    void inicializarPalabrasReservadas();
    std::vector<Token> analizarCodigo(QString codigo);
    int relacionaNumeros(char c);
    int relacionaOperadores(char c, char nextChar);
    int relacionaIdentificadores(char c);
    int relacionaCaracteres(char c);
    std::string obtenerGramema(int estadoFinal);
    void mostrarTokens(const std::vector<Token>& tokens);
    void mostrarErrores(const std::vector<Error>& errores);
    void mostrarSintaxis(const std::vector<std::string>& sintaxis);
    std::vector<Error> errores;

};

#endif
