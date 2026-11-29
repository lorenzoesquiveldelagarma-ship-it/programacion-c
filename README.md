# Programación en C

Prácticas de **Programación Aplicada y Laboratorio** (Universidad Iberoamericana, otoño 2026), hechas en pareja con Pablo Oscar Pérez Acosta. Cada archivo indica quién lo escribió.

## `practica2-aeropuertos/`

Administra aeropuertos (por clave IATA) en una lista doblemente enlazada, cada uno con su lista de vuelos; valida fechas y horas y guarda todo en un archivo de texto.

```sh
cd practica2-aeropuertos && make && ./practica2
```

## `practica3-maquina-expendedora/`

Simulación de una máquina expendedora como máquina de estados finitos (tabla de transiciones en `tables.h`), con módulos de productos, caja y ventas.

```sh
cd practica3-maquina-expendedora && gcc -o maquina maquinaExpendedora.c caja.c productos.c ventas.c && ./maquina
```
