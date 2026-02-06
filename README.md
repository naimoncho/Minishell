# 🐚 Minishell

> Minishell es mi implementación de un **shell tipo bash**, desarrollada desde cero como parte del **Common Core de 42**.  
> El objetivo del proyecto es entender en profundidad cómo funciona un intérprete de comandos real: desde el parsing del input hasta la gestión de procesos, señales y redirecciones.

Este proyecto me ha permitido trabajar a bajo nivel con **procesos Unix**, **forks**, **pipes**, **execve**, **señales**, **variables de entorno** y **gestión de memoria**, cuidando siempre el comportamiento esperado de un shell real.

---

## 📜 ¿Qué es Minishell?

Minishell es una versión simplificada de `bash` que:

- Muestra un prompt interactivo
- Interpreta comandos introducidos por el usuario
- Ejecuta binarios y builtins
- Gestiona pipes, redirecciones y variables de entorno
- Maneja señales como un shell real

Todo ello respetando las normas del proyecto y sin utilizar funciones prohibidas.

---

## 🚀 Funcionalidades

✔ Prompt interactivo  
✔ Parsing con soporte de **comillas simples y dobles**  
✔ Ejecución de comandos con rutas absolutas y relativas  
✔ Búsqueda de ejecutables en `$PATH`  
✔ **Pipes (`|`)**  
✔ **Redirecciones**:
- `<` input
- `>` output
- `>>` append
- `<<` heredoc  
✔ Expansión de variables (`$VAR`, `$?`)  
✔ Manejo correcto del **exit status**  
✔ Gestión de señales (`Ctrl-C`, `Ctrl-D`, `Ctrl-\`)  
✔ Sin memory leaks

---

## 🔧 Builtins implementados

| Comando | Descripción |
|-------|-------------|
| `echo` | Imprime texto en la salida estándar |
| `cd` | Cambia el directorio actual |
| `pwd` | Muestra el directorio actual |
| `export` | Añade o modifica variables de entorno |
| `unset` | Elimina variables de entorno |
| `env` | Muestra las variables de entorno |
| `exit` | Sale del shell |

Los builtins están implementados respetando el comportamiento de `bash`.

---

## 🧠 Funcionamiento interno

El flujo general del programa es el siguiente:

1. Lectura del input del usuario
2. Tokenización y parsing del comando
3. Construcción de las estructuras internas
4. Preparación de redirecciones y pipes
5. Creación de procesos (`fork`)
6. Ejecución (`execve`) o ejecución de builtins
7. Gestión del estado de salida y señales

El proyecto está modularizado para facilitar la lectura, el mantenimiento y el debugging.

---

## ⚙️ Compilación y ejecución

Clonar el repositorio:

bash
git clone
make
./minshell

Ejemplos: 
echo "Hola mundo"
ls -la | grep minishell
export USER=42
echo $USER
cat file.txt | wc -l

## 🚦 Señales

Minishell gestiona las señales de forma similar a `bash`, garantizando un comportamiento coherente tanto en el prompt como durante la ejecución de comandos.

| Señal / Tecla | Comportamiento |
|--------------|----------------|
| `Ctrl-C` (`SIGINT`) | Interrumpe la ejecución actual o limpia la línea y muestra un nuevo prompt |
| `Ctrl-D` (`EOF`) | Cierra el minishell si no hay input activo |
| `Ctrl-\` (`SIGQUIT`) | Ignorada (no cierra el shell ni muestra mensajes) |

Durante la ejecución de comandos externos, las señales se envían correctamente al proceso hijo, mientras que el proceso padre mantiene el control del shell.

## 📂 Estructura del proyecto

El proyecto está organizado de forma modular para facilitar la lectura, el mantenimiento y el debugging del código.  
Cada parte del shell está separada por responsabilidades claras.

minishell/
├── includes/          # Headers y estructuras principales
├── srcs/              # Código fuente
│   ├── parsing/       # Tokenización y análisis del input
│   ├── execution/     # Ejecución de comandos y pipes
│   ├── builtins/      # Implementación de builtins
│   ├── signals/       # Gestión de señales
│   └── utils/         # Funciones auxiliares
├── libft/             # Librería libft
├── Makefile           # Sistema de compilación

## 🧪 Gestión de errores

Minishell gestiona de forma controlada los distintos errores que pueden producirse durante el parsing y la ejecución de comandos, manteniendo un comportamiento consistente con `bash`.

Se contemplan, entre otros, los siguientes casos:

- Comandos inexistentes o no encontrados en `$PATH`
- Errores de permisos en archivos o ejecutables
- Errores de sintaxis (pipes o redirecciones mal formadas)
- Redirecciones inválidas o archivos inexistentes
- Errores durante la creación de procesos (`fork`, `pipe`)
- Fallos en llamadas al sistema (`dup2`, `execve`, etc.)

En todos los casos:
- Se muestra un mensaje de error claro y descriptivo
- Se actualiza correctamente el código de salida (`$?`)
- Se libera la memoria reservada para evitar fugas

El objetivo es que el shell nunca quede en un estado inconsistente y que el usuario pueda continuar utilizando el prompt tras cualquier error.

## 👤 Autor

Proyecto desarrollado por **ncheniou y pablrome**  
Como parte del **Common Core de 42**.

El objetivo principal de este proyecto ha sido comprender en profundidad el funcionamiento interno de un shell Unix, trabajando con procesos, señales y gestión de memoria a bajo nivel.
