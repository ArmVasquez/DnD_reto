# Calabozo interactivo de DnD

Este proyecto tiene como objetivo crear un sistema de base de datos que organice, gestione y recupere información relacionada con el juego. 

## Funciones implementadas
### Codice de criaturas

Se utiliza un códice de criaturas (mediante una estructura de datos), para cargar un inventario de monstruos. Este códice se encuentra en el archivo "monsters.csv". Los datos contenidos son:

- name: nombre de la criatura,
- cr: challenge rating, o que tan dificil es derrotarla,
- type: tipo de criatura,
- size: tamaño de la criatura,
- ac: armor class, o dificultad para pegarle a la criatura,
- hp: hit points,
- align: comportamiento por defecto de la criatura.

### Calabozo

Se utiliza un grafo para representar el mundo del juego y sus ubicaciones (serie de calabozoz interconectados). Cada calabozo tiene un monstruo que se selecciona aleatoriamente del códice de criaturas.

## Funciones a implementar
### Repositorio de libros de hechizos y habilidades

Usar una estructura de datos para administrar hechizos y habilidades, lo que permite a los jugadores personalizar y mantener los libros de hechizos y habilidades únicas de sus personajes. Implementar un mecanismo eficiente de búsqueda y filtrado para una selección rápida de hechizos durante el juego. Investigar 15 hechizos y habilidades qué puedes utilizar. Crea el tipo de dato abstracto para representar un hechizo y/o habilidad. Deben ser cargadas en una lista de ligada para su acceso.


