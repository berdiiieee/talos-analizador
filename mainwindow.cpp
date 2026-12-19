#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Analizador Léxico Talos");

    // Configuración inicial de la tabla de tokens
    ui->tokenTable->setColumnCount(3);
    ui->tokenTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Lexema" << "Gramema");
    ui->tokenTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Inicializar matrices y palabras reservadas
    inicializarMatrices();
    inicializarPalabrasReservadas();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::inicializarMatrices()
{
    // Inicialización de la matriz para números (enteros, flotantes, notación científica)
    // Estados: 0-inicial, 3-entero, 4-punto, 5-decimal, 6-E/e, 7-signo, 8-exponente
    // Columnas: 0-dígito, 1-punto, 2-E, 3-e, 4-+, 5--, 6-otro

    // Inicializar con -1 (error)
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            M_numeros[i][j] = 500; // Error por defecto
        }
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 30; j++) { // Ahora hasta 22
            M_operadores[i][j] = 500; // Error por defecto
        }
    }

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 5; j++) {
            M_caracteres[i][j] = 500; // Error por defecto
        }
    }

    // Estado 0 (inicial)
    M_numeros[0][0] = 3; // Dígito -> Estado 3 (entero)

    // Estado 3 (entero)
    M_numeros[3][0] = 3; // Dígito -> Se mantiene en 3
    M_numeros[3][1] = 4; // Punto -> Estado 4 (punto decimal)
    M_numeros[3][2] = 6; // E -> Estado 6 (exponente)
    M_numeros[3][3] = 6; // e -> Estado 6 (exponente)

    // Estado 4 (punto decimal)
    M_numeros[4][0] = 5; // Dígito -> Estado 5 (decimal)

    // Estado 5 (decimal)
    M_numeros[5][0] = 5; // Dígito -> Se mantiene en 5
    M_numeros[5][2] = 6; // E -> Estado 6 (exponente)
    M_numeros[5][3] = 6; // e -> Estado 6 (exponente)

    // Estado 6 (E/e)
    M_numeros[6][0] = 8; // Dígito -> Estado 8 (exponente)
    M_numeros[6][4] = 7; // + -> Estado 7 (signo)
    M_numeros[6][5] = 7; // - -> Estado 7 (signo)

    // Estado 7 (signo +/-)
    M_numeros[7][0] = 8; // Dígito -> Estado 8 (exponente)

    // Estado 8 (exponente)
    M_numeros[8][0] = 8; // Dígito -> Se mantiene en 8

    // Estado 0 (inicial)
    M_operadores[0][0] = 19; // + -> Estado 19 (suma)
    M_operadores[0][1] = 20; // - -> Estado 20 (resta)
    M_operadores[0][2] = 25; // * -> Estado 25 (multiplicación/potencia)
    M_operadores[0][3] = 21; // / -> Estado 21 (división/comentario)
    M_operadores[0][4] = 22; // \ -> Estado 22 (backslash)
    M_operadores[0][5] = 9;  // = -> Estado 9 (asignación/igual)
    M_operadores[0][6] = 10; // < -> Estado 10 (menor/menor igual)
    M_operadores[0][7] = 11; // > -> Estado 11 (mayor/mayor igual)
    M_operadores[0][8] = 12; // ! -> Estado 12 (not/diferente)
    M_operadores[0][9] = 13; // & -> Estado 13 (and)
    M_operadores[0][10] = 14; // | -> Estado 14 (or)
    M_operadores[0][11] = 15; // # -> Estado 127 (comentario)
    M_operadores[0][12] = 119; // ( -> Estado 119 (paréntesis abre)
    M_operadores[0][13] = 120; // ) -> Estado 120 (paréntesis cierra)
    M_operadores[0][14] = 121; // [ -> Estado 121 (corchete abre)
    M_operadores[0][15] = 122; // ] -> Estado 122 (corchete cierra)
    M_operadores[0][16] = 123; // ; -> Estado 123 (punto y coma)
    M_operadores[0][17] = 124; // , -> Estado 124 (coma)
    M_operadores[0][18] = 134; // . -> Estado 134 (punto)
    M_operadores[0][19] = 128; // % -> Estado 128 (modulus)

    // Transiciones para comentarios y operadores compuestos
    // Estado 19 (suma)
    M_operadores[19][0] = 129; // + -> Estado 129 (incremento)

    // Estado 20 (resta)
    M_operadores[20][1] = 130; // - -> Estado 130 (decremento)

    // Estado 21 (división)
    M_operadores[21][2] = 23; // * -> Estado 23 (inicio comentario bloque)
    M_operadores[21][3] = 24; // / -> Estado 24 (comentario línea)

    // Estado 22 (backslash)
    M_operadores[22][4] = 131; // n -> Estado 131 (comentario línea)

    // Estado 23 (comentario bloque inicio)
    // Permanece en 23 hasta encontrar *
    M_operadores[23][2] = 132; // * -> Estado 24 (posible fin comentario bloque)

    // Estado 24 (posible fin comentario bloque)
    M_operadores[24][3] = 132; // / -> Estado 132 (fin comentario bloque)

    // Estado 25 (multiplicación)
    M_operadores[25][2] = 133; // * -> Estado 133 (potencia)

    // Estados para operadores de comparación
    // Estado 9 (asignación)
    M_operadores[9][5] = 110; // = -> Estado 110 (igual)

    // Estado 10 (menor)
    M_operadores[10][5] = 112; // = -> Estado 112 (menor igual)

    // Estado 11 (mayor)
    M_operadores[11][5] = 114; // = -> Estado 114 (mayor igual)

    // Estado 12 (not)
    M_operadores[12][5] = 115; // = -> Estado 115 (diferente)

    // Estado 13 (posible and)
    M_operadores[13][9] = 117; // & -> Estado 117 (and)

    // Estado 14 (posible or)
    M_operadores[14][10] = 118; // | -> Estado 118 (or)


    // Inicializar matriz para identificadores y palabras reservadas
    // Estados: 0-inicial, 1-letra, 2-letra o dígito
    M_identificadores[0][0] = 1; // Letra minúscula -> Estado 1
    M_identificadores[0][1] = 1; // Letra mayúscula -> Estado 1
    M_identificadores[1][0] = 2; // Letra minúscula -> Estado 2
    M_identificadores[1][1] = 2; // Letra mayúscula -> Estado 2
    M_identificadores[1][2] = 2; // Dígito -> Estado 2
    M_identificadores[2][0] = 2; // Letra minúscula -> Estado 2
    M_identificadores[2][1] = 2; // Letra mayúscula -> Estado 2
    M_identificadores[2][2] = 2; // Dígito -> Estado 2

    // Inicializar matriz para caracteres y strings
    // Estado 0 (inicial)
    M_caracteres[0][0] = 15; // ' -> Estado 15 (comilla simple)
    M_caracteres[0][1] = 17; // " -> Estado 17 (comilla doble)

    // Estado 15 (comilla simple)
    M_caracteres[15][2] = 16; // cualquier carácter -> Estado 16
    M_caracteres[15][3] = 505; // ' -> Error (carácter vacío)

    // Estado 16 (carácter)
    M_caracteres[16][0] = 125; // ' -> Estado 125 (carácter constante)
    M_caracteres[16][2] = 507; // cualquier otro carácter -> Error (múltiples caracteres)

    // Estado 17 (comilla doble)
    M_caracteres[17][1] = 18; // " -> Estado 18 (string vacío)
    M_caracteres[17][2] = 17; // cualquier carácter -> se mantiene en 17

    // Estado 18 (fin string)
    M_caracteres[18][1] = 126; // " -> Estado 126 (string constante)
}

void MainWindow::inicializarPalabrasReservadas()
{
    // Añadir palabras reservadas según la imagen
    palabrasReservadas["include"] = 100;
    palabrasReservadas["library"] = 100;
    palabrasReservadas["endlib"] = 100;
    palabrasReservadas["class"] = 100;
    palabrasReservadas["endclass"] = 100;
    palabrasReservadas["int"] = 100;
    palabrasReservadas["float"] = 100;
    palabrasReservadas["char"] = 100;
    palabrasReservadas["string"] = 100;
    palabrasReservadas["if"] = 100;
    palabrasReservadas["elseif"] = 100;
    palabrasReservadas["else"] = 100;
    palabrasReservadas["endif"] = 100;
    palabrasReservadas["do"] = 100;
    palabrasReservadas["enddo"] = 100;
    palabrasReservadas["while"] = 100;
    palabrasReservadas["endwhile"] = 100;
    palabrasReservadas["read"] = 100;
    palabrasReservadas["write"] = 100;
    palabrasReservadas["def"] = 100;
    palabrasReservadas["const"] = 100;
    palabrasReservadas["of"] = 100;
    palabrasReservadas["dowhile"] = 100;
    palabrasReservadas["for"] = 100;
    palabrasReservadas["endfor"] = 100;
    palabrasReservadas["function"] = 100;
    palabrasReservadas["endfunction"] = 100;
}

int MainWindow::relacionaOperadores(char c, char nextChar)
{
    switch (c) {
    case '+': return 0;
    case '-': return 1;
    case '*': return 2;
    case '/': return 3;
    case '\\':
        // Verificar si es una secuencia de escape válida
        if (nextChar == 'n') {
            return 4; // Para \n
        }
        return 4; // Solo backslash
    case '=': return 5;
    case '<': return 6;
    case '>': return 7;
    case '!': return 8;
    case '&': return 9;
    case '|': return 10;
    case '#': return 11;
    case '(': return 12;
    case ')': return 13;
    case '[': return 14;
    case ']': return 15;
    case ';': return 16;
    case ',': return 17;
    case '.': return 18;
    case '%': return 19;
    default: return 21; // Otro
    }
}

int MainWindow::relacionaNumeros(char c)
{
    if (c >= '0' && c <= '9')
        return 0;

    switch (c) {
    case '.': return 1;
    case 'E': return 2;
    case 'e': return 3;
    case '+': return 4;
    case '-': return 5;
    default: return 6; // Otro
    }
}

int MainWindow::relacionaCaracteres(char c)
{
    if (c == '\'') return 0; // Comilla simple
    if (c == '"')  return 1; // Comilla doble
    return 2; // Cualquier otro caracter
}

int MainWindow::relacionaIdentificadores(char c)
{
    if (c >= 'a' && c <= 'z')
        return 0; // Letra minúscula
    if (c >= 'A' && c <= 'Z')
        return 1; // Letra mayúscula
    if (c >= '0' && c <= '9')
        return 2; // Dígito
    if (c == '_')
        return 0; // Tratar guion bajo como letra minúscula

    return 3; // Otro
}

std::string MainWindow::obtenerGramema(int estadoFinal)
{
    switch (estadoFinal) {
    case 100: return "palabra reservada";
    case 101: return "identificador";
    case 102: return "entero";
    case 103: return "flotante";
    case 104: return "notación científica";
    case 105: return "suma";
    case 106: return "resta";
    case 107: return "multiplicación";
    case 108: return "división";
    case 109: return "asignación";
    case 110: return "igual";
    case 111: return "menor";
    case 112: return "menor igual";
    case 113: return "mayor";
    case 114: return "mayor igual";
    case 115: return "diferente";
    case 116: return "not";
    case 117: return "and";
    case 118: return "or";
    case 119: return "paréntesis abre";
    case 120: return "paréntesis cierra";
    case 121: return "corchete abre";
    case 122: return "corchete cierra";
    case 123: return "punto y coma";
    case 124: return "coma";
    case 125: return "constante caracter";
    case 126: return "constante string";
    case 127: return "símbolo numeral";     // Símbolo # solo
    case 128: return "modulus";
    case 129: return "incremento";
    case 130: return "decremento";
    case 131: return "comentario línea";    // Comentario de línea '//'
    case 132: return "comentario bloque";
    case 133: return "potencia";
    case 134: return "punto";
    default: return "desconocido";
    }
}

std::vector<Token> MainWindow::analizarCodigo(QString codigo)
{
    std::vector<Token> tokens;
    errores.clear(); // Usar el miembro de la clase
    std::string codigoStr = codigo.toStdString();
    size_t pos = 0;

    // Debug info
    qDebug() << "Analizando código: " << codigo;

    while (pos < codigoStr.length()) {
        qDebug() << "Posición actual: " << pos << ", Caracter: " << (pos < codigoStr.length() ? QString(codigoStr[pos]) : "fin");

        // Ignorar espacios en blanco
        if (isspace(codigoStr[pos])) {
            pos++;
            continue;
        }

        // Punto de inicio del lexema actual
        size_t inicioLexema = pos;

        // Manejar punto y coma directamente para evitar problemas con la secuencia /;/
        if (codigoStr[pos] == ';') {
            Token token;
            token.id = 123; // ID para punto y coma según la imagen 2
            token.lexema = ";";
            token.gramema = "punto y coma";
            tokens.push_back(token);
            pos++;
            continue;
        }

        //  Manejar paréntesis y corchetes directamente para evitar bloqueos
        if (codigoStr[pos] == '(') {
            Token token;
            token.id = 119; // paréntesis abre
            token.lexema = "(";
            token.gramema = "paréntesis abre";
            tokens.push_back(token);
            pos++;
            continue;
        }

        if (codigoStr[pos] == ')') {
            Token token;
            token.id = 120; // paréntesis cierra
            token.lexema = ")";
            token.gramema = "paréntesis cierra";
            tokens.push_back(token);
            pos++;
            continue;
        }

        if (codigoStr[pos] == '[') {
            Token token;
            token.id = 121; // corchete abre
            token.lexema = "[";
            token.gramema = "corchete abre";
            tokens.push_back(token);
            pos++;
            continue;
        }

        if (codigoStr[pos] == ']') {
            Token token;
            token.id = 122; // corchete cierra
            token.lexema = "]";
            token.gramema = "corchete cierra";
            tokens.push_back(token);
            pos++;
            continue;
        }

        // NUEVO: Manejar el símbolo # (numeral)
        if (codigoStr[pos] == '#') {
            Token token;
            token.id = 127; // ID para símbolo numeral según imagen 1
            token.lexema = "#";
            token.gramema = "símbolo numeral";
            tokens.push_back(token);
            pos++;
            continue;
        }

        // Manejar caso especial: punto seguido de cualquier caracter
        if (codigoStr[pos] == '.') {
            // Es solo un punto (operador punto - estado 134)
            Token token;
            token.id = 134; // ID para punto según la imagen 2
            token.lexema = ".";
            token.gramema = "punto";
            tokens.push_back(token);
            pos++;
            continue;
        }

        // Analizar comentarios
        if (pos + 1 < codigoStr.length() && codigoStr[pos] == '/' && codigoStr[pos + 1] == '/') {
            // Comentario de línea (estado 131 según la imagen 2)
            size_t inicioComentario = pos;
            pos += 2; // Saltar '//'
            // Avanzar hasta el fin de línea o fin de archivo
            while (pos < codigoStr.length() && codigoStr[pos] != '\n') {
                pos++;
            }
            // Si encontramos un salto de línea, lo incluimos en el comentario
            if (pos < codigoStr.length() && codigoStr[pos] == '\n') {
                pos++;
            }
            std::string lexema = codigoStr.substr(inicioComentario, pos - inicioComentario);
            Token token;
            token.id = 131; // ID correcto para comentario de línea según imagen 2
            token.lexema = lexema;
            token.gramema = "comentario línea";
            tokens.push_back(token);
            continue;
        }

        if (pos + 1 < codigoStr.length() && codigoStr[pos] == '/' && codigoStr[pos + 1] == '*') {
            // Comentario de bloque
            size_t inicioComentario = pos;
            pos += 2; // Saltar '/*'
            bool finComentario = false;

            // Avanzar hasta encontrar '*/' o fin de archivo
            while (pos + 1 < codigoStr.length() && !finComentario) {
                if (codigoStr[pos] == '*' && codigoStr[pos + 1] == '/') {
                    pos += 2; // Saltar '*/'
                    finComentario = true;
                } else {
                    pos++;
                }
            }

            if (!finComentario) {
                // Si llegamos al fin del archivo sin cerrar el comentario
                Error err;
                err.code = ERROR_COMENTARIO_NO_CERRADO;
                err.message = "Comentario de bloque no cerrado.";
                err.lexema = codigoStr.substr(inicioComentario, pos - inicioComentario);
                errores.push_back(err);
                // Incluimos todo hasta el final como parte del comentario
                pos = codigoStr.length();
            }

            std::string lexema = codigoStr.substr(inicioComentario, pos - inicioComentario);
            Token token;
            token.id = 132; // ID para comentario de bloque
            token.lexema = lexema;
            token.gramema = "comentario bloque";
            tokens.push_back(token);
            continue;
        }

        // Analizar caracteres constantes (entre comillas simples)
        if (codigoStr[pos] == '\'') {
            size_t inicioCaracter = pos;
            pos++; // Saltar la comilla inicial
            bool caracterCerrado = false;
            bool esEscape = false;

            // Avanzar hasta encontrar la comilla de cierre o fin de archivo
            while (pos < codigoStr.length() && !caracterCerrado) {
                if (codigoStr[pos] == '\\' && !esEscape) {
                    esEscape = true;
                    pos++;
                } else if (codigoStr[pos] == '\'' && !esEscape) {
                    pos++; // Saltar la comilla final
                    caracterCerrado = true;
                } else {
                    esEscape = false;
                    pos++;
                }
            }

            std::string lexema = codigoStr.substr(inicioCaracter, pos - inicioCaracter);

            if (caracterCerrado) {
                Token token;
                token.id = 125; // ID para constante caracter según imagen 2
                token.lexema = lexema;
                token.gramema = "constante caracter";
                tokens.push_back(token);
            } else {
                Error err;
                err.code = ERROR_STRING_NO_CERRADO;
                err.message = "Constante caracter no cerrada.";
                err.lexema = lexema;
                errores.push_back(err);
            }
            continue;
        }

        // Analizar strings constantes (entre comillas dobles)
        if (codigoStr[pos] == '"') {
            size_t inicioString = pos;
            pos++; // Saltar la comilla inicial
            bool stringCerrado = false;
            bool esEscape = false;

            // Avanzar hasta encontrar la comilla de cierre o fin de archivo
            while (pos < codigoStr.length() && !stringCerrado) {
                if (codigoStr[pos] == '\\' && !esEscape) {
                    esEscape = true;
                    pos++;
                } else if (codigoStr[pos] == '"' && !esEscape) {
                    pos++; // Saltar la comilla final
                    stringCerrado = true;
                } else {
                    esEscape = false;
                    pos++;
                }
            }

            std::string lexema = codigoStr.substr(inicioString, pos - inicioString);

            if (stringCerrado) {
                Token token;
                token.id = 126; // ID para constante string según imagen 2
                token.lexema = lexema;
                token.gramema = "constante string";
                tokens.push_back(token);
            } else {
                Error err;
                err.code = ERROR_STRING_NO_CERRADO;
                err.message = "Constante string no cerrada.";
                err.lexema = lexema;
                errores.push_back(err);
            }
            continue;
        }

        // Analizar números
        if (isdigit(codigoStr[pos])) {
            int estado = 0;
            bool continuar = true;

            while (continuar && pos < codigoStr.length()) {
                char c = codigoStr[pos];
                int col = relacionaNumeros(c);

                if (col < 0 || col >= 10) {
                    // Índice fuera de límites
                    break;
                }

                int siguienteEstado = M_numeros[estado][col];

                if (siguienteEstado == 500) {
                    // Error o fin de token
                    continuar = false;
                } else {
                    estado = siguienteEstado;
                    pos++;
                }
            }

            // Verificar si es un número válido
            std::string lexema = codigoStr.substr(inicioLexema, pos - inicioLexema);
            Token token;

            // Corregir los estados según las imágenes
            if (estado == 3) { // Entero
                token.id = 102; // Estado correcto según imagen 2
                token.lexema = lexema;
                token.gramema = "entero";
            } else if (estado == 5) { // Flotante
                token.id = 103; // Estado correcto según imagen 2
                token.lexema = lexema;
                token.gramema = "flotante";
            } else if (estado == 8) { // Notación científica
                token.id = 104; // Estado correcto según imagen 2
                token.lexema = lexema;
                token.gramema = "notación científica";
            } else {
                // Número inválido
                Error err;
                err.code = ERROR_NUMERO_INVALIDO;
                err.message = "Número inválido.";
                err.lexema = lexema;
                errores.push_back(err);
                continue;
            }

            tokens.push_back(token);
            continue;
        }

        //  Analizar identificadores y palabras reservadas (incluidos los que inician con guion bajo)
        if (isalpha(codigoStr[pos]) || codigoStr[pos] == '_') {
            int estado = 0;
            bool continuar = true;

            while (continuar && pos < codigoStr.length()) {
                char c = codigoStr[pos];
                int col = relacionaIdentificadores(c);

                if (col < 0 || col >= 5) { // Protección
                    break;
                }

                int siguienteEstado = M_identificadores[estado][col];

                if (siguienteEstado < 1 || siguienteEstado > 2) { // Estados válidos son 1 y 2
                    continuar = false;
                } else {
                    estado = siguienteEstado;
                    pos++;
                }
            }

            // Verificar si es un identificador válido
            if (estado == 1 || estado == 2) {
                std::string lexema = codigoStr.substr(inicioLexema, pos - inicioLexema);
                Token token;

                // Verificar si es una palabra reservada
                auto it = palabrasReservadas.find(lexema);
                if (it != palabrasReservadas.end()) {
                    token.id = 100; // ID para palabras reservadas según imagen 2
                    token.lexema = lexema;
                    token.gramema = "palabra reservada";
                } else {
                    token.id = 101; // ID para identificadores según imagen 2
                    token.lexema = lexema;
                    token.gramema = "identificador";
                }

                tokens.push_back(token);
            } else {
                std::string lexema = codigoStr.substr(inicioLexema, pos - inicioLexema);
                Error err;
                err.code = ERROR_IDENTIFICADOR_INVALIDO;
                err.message = "Identificador inválido.";
                err.lexema = lexema;
                errores.push_back(err);
            }
            continue;
        }

        // Analizar operadores y símbolos (excluimos los que ya manejamos directamente)
        char c = codigoStr[pos];
        char nextChar = (pos + 1 < codigoStr.length()) ? codigoStr[pos + 1] : '\0';
        int col = relacionaOperadores(c, nextChar);

        // Verificar límites
        if (col < 0 || col >= 22) {
            Error err;
            err.code = ERROR_OPERADOR_INVALIDO;
            err.message = "Índice de columna fuera de límites para operadores.";
            err.lexema = std::string(1, c);
            errores.push_back(err);
            pos++;
            continue;
        }

        int estado = 0;
        int siguienteEstado = M_operadores[estado][col];

        if (siguienteEstado != 500) {
            estado = siguienteEstado;
            pos++;

            // Verificar operadores de dos caracteres
            if (pos < codigoStr.length()) {
                char c2 = codigoStr[pos];
                int col2 = relacionaOperadores(c2, (pos + 1 < codigoStr.length()) ? codigoStr[pos + 1] : '\0');

                if (col2 >= 0 && col2 < 22) {
                    int estadoTemp = M_operadores[estado][col2];

                    if (estadoTemp != 500) {
                        estado = estadoTemp;
                        pos++;
                    }
                }
            }

            std::string lexema = codigoStr.substr(inicioLexema, pos - inicioLexema);
            Token token;

            // Corregir los estados para operadores según las imágenes
            switch (estado) {
            case 19: // Suma
                token.id = 105; // Corregido según imagen 2
                break;
            case 20: // Resta
                token.id = 106; // Corregido según imagen 2
                break;
            case 25: // Multiplicación
                token.id = 107; // Corregido según imagen 2
                break;
            case 21: // División
                token.id = 108; // Corregido según imagen 2
                break;
            case 9: // Asignación
                token.id = 109; // Corregido según imagen 1
                break;
            default:
                // Para otros estados que usan el mismo valor como ID
                token.id = estado;
                break;
            }

            token.lexema = lexema;
            token.gramema = obtenerGramema(token.id); // Usamos el ID corregido
            tokens.push_back(token);
            continue;
        }

        // Caracteres no reconocidos
        Error err;
        err.code = ERROR_CARACTER_NO_RECONOCIDO;
        err.message = "Carácter no reconocido.";
        err.lexema = std::string(1, codigoStr[pos]);
        errores.push_back(err);
        pos++;
    }

    // Mostrar errores
    mostrarErrores(errores);
    return tokens;
}

void MainWindow::mostrarTokens(const std::vector<Token>& tokens)
{
    ui->tokenTable->clearContents();
    ui->tokenTable->setRowCount(tokens.size());

    for (size_t i = 0; i < tokens.size(); i++) {
        ui->tokenTable->setItem(i, 0, new QTableWidgetItem(QString::number(tokens[i].id)));
        ui->tokenTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(tokens[i].lexema)));
        ui->tokenTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(tokens[i].gramema)));
    }
}

void MainWindow::mostrarErrores(const std::vector<Error>& errores)
{
    ui->errorList->clear();

    for (const auto& error : errores) {
        QString errorMsg = QString("[%1] %2: '%3'")
        .arg(error.code)
            .arg(QString::fromStdString(error.message))
            .arg(QString::fromStdString(error.lexema));
        ui->errorList->addItem(errorMsg);
    }
}

void MainWindow::mostrarSintaxis(const std::vector<std::string>& sintaxis)
{
    ui->sintaxisList->clear();

    for (const auto& s : sintaxis) {
        ui->sintaxisList->addItem(QString::fromStdString(s));
    }
}

void MainWindow::on_btnAbrir_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Abrir Archivo", "", "Archivos Talos (*.tls);;Todos los archivos (*)");

    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "No se pudo abrir el archivo.");
        return;
    }

    QTextStream in(&file);
    ui->codigoText->setPlainText(in.readAll());
    file.close();
}

void MainWindow::on_btnLimpiar_clicked()
{
    ui->codigoText->clear();
    ui->tokenTable->clearContents();
    ui->tokenTable->setRowCount(0);
    ui->errorList->clear();
    ui->sintaxisList->clear();
}

void MainWindow::on_btnAnalizar_clicked()
{
    QString codigo = ui->codigoText->toPlainText();
    if (codigo.isEmpty()) {
        QMessageBox::warning(this, "Advertencia", "El código fuente está vacío.");
        return;
    }

    std::vector<Token> tokens = analizarCodigo(codigo);
    mostrarTokens(tokens);
}

void MainWindow::on_btnGuardar_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Guardar Código", "",
                                                    "Archivos Talos (*.tls);;Archivos de texto (*.txt);;Todos los archivos (*)");

    if (fileName.isEmpty()) {
        return;
    }

    // Verificar si el archivo tiene la extensión .tls, si no, añadirla
    if (!fileName.endsWith(".tls") && !fileName.endsWith(".txt")) {
        fileName += ".tls";
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "No se pudo guardar el archivo.");
        return;
    }

    QTextStream out(&file);

    // Guardar solo el código fuente si es un archivo .tls
    if (fileName.endsWith(".tls")) {
        out << ui->codigoText->toPlainText();
    } else {
        // Guardar el análisis completo si es otro tipo de archivo
        // Guardar código fuente
        out << "CÓDIGO FUENTE:\n";
        out << ui->codigoText->toPlainText() << "\n\n";

        // Guardar tokens
        out << "TOKENS:\n";
        out << "ID\tLexema\tGramema\n";
        for (int i = 0; i < ui->tokenTable->rowCount(); i++) {
            out << ui->tokenTable->item(i, 0)->text() << "\t";
            out << ui->tokenTable->item(i, 1)->text() << "\t";
            out << ui->tokenTable->item(i, 2)->text() << "\n";
        }
        out << "\n";

        // Guardar errores
        out << "ERRORES:\n";
        for (int i = 0; i < ui->errorList->count(); i++) {
            out << ui->errorList->item(i)->text() << "\n";
        }
        out << "\n";

        // Guardar sintaxis
        out << "SINTAXIS:\n";
        for (int i = 0; i < ui->sintaxisList->count(); i++) {
            out << ui->sintaxisList->item(i)->text() << "\n";
        }
    }

    file.close();
    QMessageBox::information(this, "Éxito", "Archivo guardado correctamente.");
}

void MainWindow::on_btnSalir_clicked()
{
    QApplication::quit();
}
