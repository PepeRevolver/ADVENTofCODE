# Advent of Code 2026

Aquí están las soluciones de los retos del *Advent of Code 2026* que hemos elegido para la asignatura. Cada día está en su carpeta, programado en C++ usando los temas vistos en clase.

## 1. Días entregados

| Día | Fichero | Tema / Estructura | Autor |

| Día 1 | `Dia1/dia1.cpp` | Tablas Hash | Josep Pérez |

**Qué uso:**
* Implementé la clase `TablaFrecuencias` usando un vector que empieza con 5003 casillas (un número primo para repartir mejor los IDs con el módulo) y sondeo lineal para resolver colisiones. Además añadí control para IDs negativos y un `rehash` sencillo que amplía la tabla si se ocupa más de la mitad (Me lo recomendó Gemini). Luego recorro la tabla una vez para sacar los 3 más repetidos (Parte 1) y otra para los 3 menos repetidos (Parte 2), guardando las multiplicaciones en `long long`.

**Por qué lo elegí:**
* Elegí este día porque vi bastante claro lo de usar una tabla hash para ir contando cuántas veces sale cada ID. En vez de guardar todos los números y ordenarlos, vas leyendo el fichero y sumando 1 cada vez que te vuelve a salir el mismo.

| Día 8 | `Dia8/dia8.cpp` | Divide y Vencerás | Josep Pérez |

  **Qué uso:**
  * En la clase `WordPass` implementé `obtenerLetra` de forma recursiva para retroceder desde una posición hasta caer en la `seed` inicial (caso base). Para saber en qué paso toca cada letra uso búsqueda binaria recursiva (`buscarPaso`, con tope `4000000000LL`) y la suma triangular en `letrasAnadidas`, dividiendo el factor par entre 2 antes de multiplicar para no desbordar `long long`. `obtenerPassword` junta las letras pedidas, y en la Parte 2 simplemente se suma `10^14` al inicio.
 
 **Por qué lo elegí:**
* En la Parte 2 hay que consultar posiciones alrededor de `10^14`, así que generar el texto normal en memoria sería imposible.


## 2. Cómo compilar y ejecutar

* Lo primero es colocarse en la raiz del directorio y realizar un `make` (el makefile debe estar en la raiz).
* A continuación ejecutamos el día que queramos de esta forma: `./DiaX/diaX DireccionFichero.txt` donde X es el numero del dia, y los ficheros si estan en la raiz del directorio mejor (La ruta es mas simple).
* Para limpiar, realizar un `make clean`
