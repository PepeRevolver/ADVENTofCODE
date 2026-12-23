# Advent of Code 2026

Aquí están las soluciones de los retos del *Advent of Code 2026* que hemos elegido para la asignatura. Cada día está en su carpeta, programado en C++ usando los temas vistos en clase.

## 1. Días entregados

| Día | Fichero | Tema / Estructura | Autor |

| Día 1 | `Dia1/dia1.cpp` | Tablas Hash | Josep Pérez |

* **Qué uso:**
* Para esto hice una clase (`TablaFrecuencias` como me recomendasteis en la correción) con un vector que empieza con 5003 casillas (un número primo para que los IDs se repartan mejor). Cada sitio guarda el ID, cuántas veces aparece y si está ocupado o no. Si al calcular la posición ya está pillada por otro número, va mirando la siguiente (sondeo lineal). Además le añadí dos cosas básicas (me las recomendo Gemini al revisar el codigo):
- Si entra algún ID negativo, lo paso a positivo para que no dé fallo el índice.
- Si la tabla se llena más de la mitad, la hago más grande (`rehash`) y vuelvo a meter lo que había.
* Al final recorro la tabla una vez para sacar los 3 números que más salen (Parte 1) y otra para los 3 que menos (Parte 2), y los multiplico. Uso `long long` porque las multiplicaciones salen grandes.
* **Por qué lo elegí:**Elegí este día porque vi bastante claro lo de usar una tabla hash para ir contando cuántas veces sale cada ID. En vez de guardar todos los números y ordenarlos, vas leyendo el fichero y sumando 1 cada vez que te vuelve a salir el mismo.

| Día 8 | `Dia8/dia8.cpp` | Divide y Vencerás | Josep Pérez |

* **Qué uso:**
  * Una función recursiva (`obtenerLetra`) que, en lugar de construir la cadena entera, calcula la letra en la posición `pos` yendo hacia atrás hasta llegar a la `seed` inicial (caso base).
  * Búsqueda binaria recursiva (`buscarPaso`) para encontrar en qué paso cae una posición concreta, usando una cota superior fija (`4000000000LL`).
  * La fórmula (`letrasAnadidas`) para saber cuántas letras se han añadido tras `n` pasos, dividiendo primero el factor par entre 2 para evitar desbordamientos en `long long`.
  * En la Parte 1 y la Parte 2 se reutiliza `obtenerPassword`; en la Parte 2 solo se suma `100000000000000` (`10^14`) a la posición inicial.
* **Por qué lo elegí:** en la Parte 2 hay que consultar posiciones alrededor de `10^14`, así que generar el texto normal en memoria sería imposible.


## 2. Cómo compilar y ejecutar

* Lo primero es colocarse en la raiz del directorio y realizar un `make` (el makefile debe estar en la raiz).
* A continuación ejecutamos el día que queramos de esta forma: `./DiaX/diaX DireccionFichero.txt` donde X es el numero del dia, y los ficheros si estan en la raiz del directorio también mejor.
* Para limpiar, realizar un `make clean`
