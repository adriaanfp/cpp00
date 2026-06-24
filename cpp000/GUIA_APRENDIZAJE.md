# 📘 Guía de Aprendizaje: C++ Module 00

¡Bienvenido a C++! Esta guía desglosa los conceptos utilizados en tu código para que entiendas *qué* estás haciendo y *por qué*, marcando la transición desde C.

---

## 1. Conceptos Básicos (ex00: Megaphone)

El ejercicio `megaphone` es tu "Hola Mundo" en C++, pero gritando. Aquí vemos las primeras grandes diferencias con C.

### 📤 `std::cout` vs `printf`
En C usabas `printf("Hola %s", nombre);`.
En C++ usamos **Streams (Flujos)**: `std::cout` (Character Output).

```cpp
std::cout << "* LOUD NOISE *" << std::endl;
```

- **`std`**: Es el **Namespace** (apellido). Todas las funciones estándar de C++ viven aquí para no chocar con tus nombres.
- **`::`**: Operador de resolución de ámbito. "Busca `cout` dentro de `std`".
- **`<<`**: Operador de inserción. Imagina que empujas los datos hacia la salida.
- **`std::endl`**: Salto de línea (`\n`) + `flush` (fuerza a escribir en pantalla inmediatamente).

### 🔡 Namespaces Estándar
¿Viste `#include <iostream>`? No tiene `.h`.
- En C++ moderno (y C++98), las librerías estándar pierden el `.h`.
- `<cctype>` es la versión C++ de `<ctype.h>`.

### 🔄 Casting
```cpp
(char)std::toupper(argv[i][j])
```
C++ es más estricto con los tipos. `toupper` devuelve un `int`, así que lo casteamos explícitamente a `char` para imprimirlo como letra.

---

## 2. Programación Orientada a Objetos (ex01: PhoneBook)

Aquí es donde C++ brilla. Dejamos de pensar en "funciones y variables sueltas" y pensamos en **Objetos**.

### 🏗️ Clases y Objetos
- **Clase (`Contact`)**: Es el **molde**. Define cómo *debería* ser un contacto (tiene nombre, número, etc.).
- **Objeto**: Es la **galleta** creada con ese molde.
    - `Contact instance;` crea una galleta real en memoria.

### 🔒 Encapsulamiento (`private` vs `public`)
Esta es la regla de oro de la POO.

```cpp
class Contact {
    private:
        std::string _firstName; // Nadie puede tocar esto desde fuera
    public:
        void setFirstName(std::string str); // Esto sí lo pueden usar
};
```

- **¿Por qué?** Seguridad.
    - Si `_firstName` fuera pública, cualquiera podría ponerle basura o borrarla por error.
    - Al hacerlo `private`, obligas a usar tus funciones (`setters`) para modificarla. Tú tienes el control.

### ⚙️ Getters y Setters
Son los porteros de tus datos privados.
- **Setter (`setFirstName`)**: "Toma este dato, revísalo (si quieres) y guárdalo".
- **Getter (`getFirstName`)**: "Te doy una copia del dato para que lo leas, pero no toques el original".
    - `const` al final (`get() const`): Promesa de que esta función **NO** modificará nada dentro de la clase.

---

## 3. Estructuras de Datos y Lógica (PhoneBook)

### 📚 Array de Objetos
```cpp
Contact _contacts[8];
```
En lugar de `struct` complejos o `malloc`, simplemente creamos un array de 8 instancias de la clase `Contact`. Cada una tiene sus propias variables internas (`_firstName`, etc.).

### 🔄 El Índice Circular (La magia del `%`)
```cpp
this->_nextIndex = (this->_nextIndex + 1) % 8;
```
El sujeto pide que si añades un 9º contacto, sobrescribas el 1º.
- `0 % 8 = 0`
- `7 % 8 = 7`
- `8 % 8 = 0` -> ¡Vuelve al principio automáticamente!

### 📝 Strings de C++ (`std::string`)
Adiós a `char *`, `malloc`, `strlen`, `strcpy`...
`std::string` es una clase que gestiona el texto por ti.
- Se redimensiona sola.
- Puedes copiar con `=`.
- Puedes concatenar con `+`.
- Tiene métodos útiles: `length()`, `substr()`, `empty()`.

### 📊 Formateo de Output (`iomanip`)
Para hacer la tabla bonita usamos `<iomanip>`:
- **`std::setw(10)`**: "Ocupa exactamente 10 espacios para lo siguiente que imprimas". Alinea las columnas perfectamente.

### ⌨️ Input Seguro (`std::getline`)
```cpp
std::getline(std::cin, input);
```
En C usabas `scanf`. `scanf` es peligroso y se rompe con espacios.
`getline` lee **toda la línea** hasta que pulsas Enter. Es mucho más robusto para leer nombres compuestos (ej: "Juan Pablo").

---

## 4. Validaciones "Strict C++98"

Para cumplir con la norma estricta de 42:
- **No usamos `std::stoi`** (C++11). Usamos `std::atoi` (legacy C) para convertir texto a número.
- **Validación manual**: Recorremos el string con `isdigit` para asegurarnos de que es un número antes de convertirlo. Esto evita que el programa explote si el usuario escribe "hola".

---

## Resumen Visual
- **.hpp**: El "Menú" (Declaraciones: qué hace la clase).
- **.cpp**: La "Cocina" (Implementación: cómo lo hace).
- **Makefile**: La "Receta" (Instrucciones para compilar todo junto).

¡Has construido una mini base de datos en memoria usando POO! 🚀
