# Advent of Code 2026

Aquí están las soluciones de los retos del *Advent of Code 2026* que hemos elegido para la asignatura. Cada día está en su carpeta, programado en C++ usando los temas vistos en clase.

Los dias que forman parte de la entrega son el 1, el 6, el 7, y el 8. (No hemos encontrado ningun dia que encaje del todo con programación dinamica)

## 1. Días entregados

### Día 1 - Dusty Shed (Josep Pérez)
- **Técnica:** Tablas hash (con sondeo lineal y `rehash`).
- **Porqué lo elegí:** Elegí este día porque vi bastante claro lo de usar una tabla hash para ir contando cuántas veces sale cada ID. En vez de guardar todos los números y ordenarlos, vas leyendo el fichero y sumando 1 cada vez que te vuelve a salir el mismo.

### Día 6 - Obscured Airfield (Juan Villegas)
- **Técnica:** Grafos (búsqueda/recorrido sobre grafos).
- **Porqué lo elegí:** Escogí este día para hacerlo con grafos porque observe que se podría realizar con grafos, porque cada elemento es un nodo, y las relaciones entre estas son las aristas. Así resulta mucho más directo recorrer los caminos

### Día 7- LavaFlows (Juan Villegas y Xavier Lleonart)
- **Técnica:** Árbol binario(recorrido postorden)
- **Porqué lo elegí:** Escogí este método porque observé que cada ubicación podía depender de una o dos ubicaciones anteriores, por lo que al evaluarlo en postorden resolvería primero los hijos y luego se calcula el nodo padre.
  
### Día 8 - Word Pass (Josep Pérez)
- **Técnica:** Divide y vencerás (búsqueda binaria recursiva).
- **Porqué lo elegí:** En la Parte 2 piden posiciones enormes donde no cabe la cadena entera, y con este enfoque sale rápido y sin apenas memoria.

## 2. Cómo compilar y ejecutar

* Lo primero es colocarse en la raiz del directorio y realizar un `make` (el makefile debe estar en la raiz).
* A continuación ejecutamos el día que queramos de esta forma: `./DiaX/diaX DireccionFichero.txt` donde X es el numero del dia, y los ficheros si estan en la raiz del directorio mejor (La ruta es mas simple).
* Para limpiar, realizar un `make clean`
