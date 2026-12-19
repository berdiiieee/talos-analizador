# Talos: analizador del lenguaje

**Talos** es un lenguaje de programación diseñado desde cero: su gramática, sus palabras reservadas y sus reglas. Este repositorio tiene su analizador léxico, una app de escritorio en **C++ y Qt 6**, y la documentación del lenguaje y de las etapas siguientes del compilador.

## Qué hace

- Abre un archivo de código Talos o recibe el texto escrito en la ventana.
- Lo recorre con **autómatas finitos**, cada uno con su matriz de transición:
  - números: enteros, flotantes y notación científica;
  - operadores aritméticos, relacionales, lógicos, de asignación, incremento y decremento;
  - identificadores y palabras reservadas;
  - caracteres y cadenas, con secuencias de escape;
  - comentarios de línea y de bloque.
- Reconoce 35 tipos de token y muestra cada uno en una tabla con su **ID, lexema y gramema**.
- Lista los errores léxicos con su código: número inválido, identificador inválido, carácter no reconocido, comentario o cadena sin cerrar, operador inválido y secuencia de escape inválida.
- Guarda el resultado en un archivo.

Palabras reservadas: `include` `library` `endlib` `class` `endclass` `int` `float` `char` `string` `if` `elseif` `else` `endif` `do` `enddo` `while` `endwhile` `dowhile` `for` `endfor` `function` `endfunction` `read` `write` `def` `const` `of`.

## Cómo compilarlo

Con Qt Creator: abre `talosAnalizador.pro` y ejecuta.

Desde la terminal:

```bash
qmake talosAnalizador.pro && make
```

## Documentación (`docs/`)

| Archivo | Contenido |
|---|---|
| `especificacion-talos.pdf` | Definición del lenguaje |
| `diagramas-de-sintaxis.pdf` | Diagramas de sintaxis del analizador |
| `cuadruplos.pdf` | Generación de código intermedio con cuádruplos |
| `manual-tecnico.pdf` · `manual-de-usuario.pdf` | Manuales del analizador |

## Estructura

```
main.cpp            Arranque de la app
mainwindow.h/.cpp   Autómatas, matrices de transición, tabla de palabras reservadas y manejo de errores
mainwindow.ui       Ventana (Qt Designer)
talosAnalizador.pro Proyecto de qmake
```
