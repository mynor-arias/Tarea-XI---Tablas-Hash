# Tarea - Hash CSV

Implementacion de tabla hash en C++ y Java para cargar estudiantes desde un archivo CSV.

---

## Estructura del repositorio

```
tarea-hash-csv/
├── cpp-hash/
│   ├── main.cpp
│   └── estudiantes.csv
├── java-hashmap/
│   ├── src/main/java/Main.java
│   ├── src/main/java/Estudiante.java
│   └── estudiantes.csv
├── evidencias/
│   └── evidencia.pdf
└── README.md
```

---

## Como ejecutar en C++

1. Abrir una terminal en la carpeta `cpp-hash`
2. Compilar:
```
g++ main.cpp -o programa
```
3. Ejecutar:
```
./programa
```
> En Windows: `programa.exe`

---

## Como ejecutar en Java

1. Abrir una terminal en la carpeta `java-hashmap`
2. Compilar:
```
javac -cp src/main/java src/main/java/Estudiante.java src/main/java/Main.java -d target/classes
```
3. Ejecutar:
```
java -cp target/classes Main
```

> El archivo `estudiantes.csv` debe estar en la misma carpeta donde se ejecuta el programa.