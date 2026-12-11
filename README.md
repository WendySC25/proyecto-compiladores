# catc: compilador de una calculadora de 8 bits

**Autoras:** Michelle Ariadna García Díaz y Wendy Sánchez Cortés.

## Compilar

```
cmake -S . -B build
cmake --build build
```

## Ejecutar

```
# Desde un archivo
./build/catc <archivo>

# Desde la línea de comandos
./build/catc -e "tabby x purrs 10 meow"
```

## Pruebas

```
./build/catc pruebas/valido.cat
./build/catc pruebas/error_sintaxis.cat
./build/catc pruebas/error_lexico.cat
./build/catc pruebas/error_semantico.cat
```