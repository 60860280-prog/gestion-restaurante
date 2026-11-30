# Gestión de Pedidos de un Restaurante

Proyecto de Estructura de Datos - Universidad Continental

- **Docente:** Edgar Quispe Ccapacca
- **Autor:** David Enrique Huamanttica

## Descripción

Sistema de consola en C++ (Dev-C++) que simula la gestión de pedidos de un restaurante. Todas las estructuras son dinámicas, lineales y están hechas desde cero, sin librerías predefinidas.

## Estructuras de datos

| Estructura | Uso en el restaurante |
|---|---|
| Lista enlazada | Registro de todos los pedidos |
| Cola de prioridad | Cocina: sale primero el pedido más urgente |
| Pila | Despensa: la última reserva es la primera en salir (LIFO) |

## Funciones principales

- Registrar, cancelar, buscar y cambiar prioridad de pedidos
- Enviar pedidos a cocina y prepararlos por prioridad
- Reservar y liberar ingredientes de la despensa (capacidad 100 porciones)
- Guardar y cargar el estado en `restaurante.txt`

## Cómo ejecutar

1. Abrir `GestionRestaurante.cpp` en Dev-C++
2. Compilar y ejecutar (F11)# gestion-restaurante
