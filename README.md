# Advent of Code 2026

Aquí están las soluciones de los retos del *Advent of Code 2026* que hemos elegido para la asignatura. Cada día está en su carpeta, programado en C++ usando los temas vistos en clase.

1. Días entregados

| Día | Fichero | Tema / Estructura | Autor |

| Día 1 | Dia1/dia1.cpp | Tablas Hash (división y sondeo lineal) | Josep Pérez |
| Día 8 | Dia8/dia8.cpp | Divide y Vencerás (búsqueda binaria y recursión) | Josep Pérez |


2. Explicación de cada día

### Tablas Hash — Día 1 (Dia1/dia1.cpp, Josep Pérez)

* **Por qué elegimos este problema:** Nos pareció bastante directo para practicar tablas hash. Al tener una lista de IDs repetidos sin saber cuáles iban a salir, venía muy bien para contar cuántas veces aparece cada uno y meter todo en una clase sencilla.
* **Qué hicimos:** Metimos la tabla dentro de la clase `TablaFrecuencias` usando un `vector<Entrada>` de tamaño `5003`. Cada hueco guarda el `id`, cuántas veces sale (`cantidad`) y si está `ocupado`. Para sacar la posición usamos `id % tam`, y si el sitio ya está pillado avanzamos al siguiente. Si el ID ya estaba, le sumamos 1 al contador en vez de meterlo otra vez. Al final recorremos la tabla con `productoMasRepetidos()` y `productoMenosRepetidos()` para sacar los 3 de cada parte y multiplicarlos.
* **Eficiencia:** Al meter los `n` datos va en $O(n)$ de media, y al final da dos vueltas a las `m` casillas para sacar los máximos y mínimos, así que $O(m)$. En memoria ocupa $O(m)$ (las `5003` posiciones).
* **Otras ideas que descartamos:**
  * Usar un array gigante usando el propio ID como índice: si los IDs son muy grandes o vienen muy sueltos, desperdicias muchísima memoria.
  * Guardarlos todos en un `vector` y ordenarlos para contar los repetidos: salía más lento ($O(n \log n)$) y además queríamos usar tablas hash.
* **Fallos que tuvimos:** Al multiplicar los 3 IDs podía desbordarse el `int`, así que pasamos los IDs y el resultado a `long long`. También nos liamos un poco al principio buscando los 3 menos repetidos porque el mínimo empezaba en `0`, y lo arreglamos comprobando si `min1 == 0` (y lo mismo con `min2` y `min3`) para meter los primeros valores.

### Divide y Vencerás — Día 8 (Dia8/dia8.cpp, Josep Pérez)

* **Por qué elegimos este problema:** Al leer la Parte 1 parecía de ir creando el texto paso a paso sin más, pero en la Parte 2 te hacen sumar `100000000000000` al punto de inicio y generar esa cadena entera es imposible. Nos gustó porque obligaba a darle la vuelta y tirar de recursión y búsqueda binaria.
* **Qué hicimos:** En vez de construir el texto entero, la clase `WordPass` va hacia atrás desde la posición que queremos leer hasta caer en la inicial. Como en cada paso `n` se añaden `n` letras, usamos una búsqueda binaria recursiva (`buscarPaso`) para averiguar en qué paso se creó esa letra. Luego sacamos de qué posición anterior se copió invertida y llamamos otra vez a `obtenerLetra` de forma recursiva hasta que la posición cabe dentro de la `seed`. Para la Parte 2 reutilizamos la misma clase sumándole `100000000000000LL` al inicio.
* **Eficiencia:** `buscarPaso` busca entre `1` y `4000000000LL`, así que por cada letra hace como mucho unas 32 comprobaciones. Además, cada llamada recursiva de `obtenerLetra` baja el número muchísimo, así que incluso en la Parte 2 da muy pocas vueltas (unas 5 o 6 llamadas por letra). De memoria no gasta casi nada, solo la pila de las llamadas recursivas.
* **Otras ideas que descartamos:** Ir alargando un `string` paso por paso hasta llegar a la posición pedida. Con el ejemplo corto funciona, pero en la Parte 2 no hay memoria ni tiempo que aguante.
* **Fallos que tuvimos:** Con números tan grandes, `n * (n + 1) / 2` se pasaba del límite de `long long` al multiplicar antes de dividir; lo solucionamos dividiendo primero entre 2 el que sea par. También tuvimos que poner `LL` en los números grandes y tener cuidado con restar 1 al leer la `seed` (`seed[pos - 1]`), porque el enunciado cuenta desde el 1 y C++ desde el 0.
