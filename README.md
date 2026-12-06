# Vamana + NSSG en USearch

Este repositorio añade a USearch una implementación en memoria de Vamana con poda direccional NSSG. El comparador permite medir el tiempo de construcción, el tiempo medio de búsqueda y el recall de Vamana.

Los datos SIFT no están incluidos. Para ejecutar las pruebas, proporciona `sift_base.fvecs` y `sift_query.fvecs`. Para evaluar la base completa también necesitas el ground truth oficial `sift_groundtruth.ivecs`.

## Obtener el repositorio

Clona el repositorio y sus submódulos:

```sh
git clone --recurse-submodules https://github.com/DiegoAst04/EDA-Final.git
cd EDA-Final
```

## Compilar

Desde la raíz del repositorio, en MinGW:

```powershell
g++ -std=c++17 -O3 -march=native -I include Vamana/compare_sift.cpp -o Vamana/compare_sift.exe
```

En Linux o macOS:

```sh
g++ -std=c++17 -O3 -I include Vamana/compare_sift.cpp -o Vamana/compare_sift
```

## Ejecutar y medir recall

El comparador recibe estos argumentos:

```text
compare_sift puntos consultas k motor base.fvecs consultas.fvecs [groundtruth.ivecs]
```

- `puntos`: cantidad máxima de vectores base que se cargan desde el inicio del archivo.
- `consultas`: cantidad de consultas que se procesan desde el inicio del archivo.
- `k`: cantidad de vecinos que devuelve cada búsqueda.
- `motor`: usa `vamana` para ejecutar esta implementación.
- Los últimos argumentos indican las rutas a los archivos SIFT. El ground truth es opcional al probar un subconjunto.

Vamana usa grado máximo `R=32`, expansión de construcción `L=64`, expansión de búsqueda `64` y umbral angular de `60°`. Durante la construcción muestra el progreso de sus dos pasadas.

En PowerShell, sustituye `D:/datos/...` por las rutas reales de tus archivos. Ejecuta las pruebas de una en una, aumentando el número de puntos:

```powershell
.\Vamana\compare_sift.exe 100 10 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 300 10 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 1000 10 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 1500 10 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 5000 20 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 10000 50 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 100000 50 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs"
.\Vamana\compare_sift.exe 1000000 50 10 vamana "D:/datos/sift_base.fvecs" "D:/datos/sift_query.fvecs" "D:/datos/sift_groundtruth.ivecs"
```

Si omites el ground truth, el comparador calcula los vecinos exactos entre los puntos cargados. El recall de esas pruebas corresponde al subconjunto. En la prueba con un millón de vectores, proporciona el ground truth oficial que corresponde a la base completa.

La salida contiene el tiempo de construcción (`build_ms`), el tiempo medio por consulta (`search_us_per_query`) y `recall@k`.
