# N-Features — Pairtial DeusFX

> Revision 0.1 | 2026-12-09 | Baseline: Build 0002 | Proposed normative baseline; changes via ADR and review.

## Registry rules
713 source entries retained verbatim in Spanish (whitespace normalized), plus 25 project-specific entries. Source IDs are preserved as DFX-F-0001–0713. H/H22/P/N/F are external author labels, not independently verified claims; DFX denotes our additions. Overlaps are intentional until reviewed; never delete IDs, mark superseded and link replacement. Milestones are provisional domain-level routing, not commitments. Planned does not mean absent: it means no feature-specific verification has been recorded. Partial requires remaining acceptance criteria. Verified requires build, test, platform and reviewer evidence. CSV is a machine-readable snapshot; regenerate it when this registry changes. Each feature must receive a measurable acceptance test before implementation; blank CSV acceptance/owner/build/evidence fields are intentionally unassigned.

| ID | Feature | Origin | Target | Status |
|---|---|---|---|---|
| DFX-F-0001 | Grafo dirigido de nodos con evaluación bajo demanda (cooking) | H | M2 | partial |
| DFX-F-0002 | Invalidación incremental: solo se recalculan los nodos dependientes | H | M2 | planned |
| DFX-F-0003 | Caché de resultados por nodo con claves hash | H, P | M2 | planned |
| DFX-F-0004 | Evaluación perezosa: solo se computa lo que pide la salida visible | H | M2 | planned |
| DFX-F-0005 | Expresiones en parámetros (Python y lenguaje propio) | H | M2 | planned |
| DFX-F-0006 | Referencias entre parámetros y entre nodos (rutas relativas) | H | M2 | planned |
| DFX-F-0007 | Parámetros animables con keyframes | H | M2 | planned |
| DFX-F-0008 | Distinción entre nodos dependientes del tiempo y estáticos | H | M2 | planned |
| DFX-F-0009 | Subredes y subgrafos anidados | H | M2 | planned |
| DFX-F-0010 | Contextos de red por dominio (escena, geometría, dinámica, canales, imagen, USD, tareas) | H | M2 | planned |
| DFX-F-0011 | Bucles For-Each por pieza, por número y por atributo, con feedback | H | M2 | planned |
| DFX-F-0012 | Bloques compilados para ejecutar bucles en paralelo | H | M2 | planned |
| DFX-F-0013 | Nodos utilitarios: Switch, Null, Output, Object Merge | H | M2 | planned |
| DFX-F-0014 | Flags de nodo: display, render, template, bypass | H | M2 | planned |
| DFX-F-0015 | Bloqueo de nodos con datos congelados (lock, stash) | H | M2 | planned |
| DFX-F-0016 | Detección de ciclos en el grafo | P | M2 | partial |
| DFX-F-0017 | Cancelación e interrupción de evaluaciones largas | H | M2 | planned |
| DFX-F-0018 | Evaluación paralela multihilo de ramas independientes | H, P | M2 | planned |
| DFX-F-0019 | Presupuestos de memoria y desalojo de caché configurables | P | M2 | planned |
| DFX-F-0020 | Reproducibilidad determinista con semillas | H, P | M2 | planned |
| DFX-F-0021 | Generación de variantes mediante semillas | H | M2 | planned |
| DFX-F-0022 | Parámetros añadidos por el usuario (spare parameters) | H | M2 | planned |
| DFX-F-0023 | Takes: variaciones de parámetros sobre la misma escena | H | M2 | planned |
| DFX-F-0024 | Contrato de nodo versionado: tipo, versión, esquema, requisitos de memoria | P | M2 | partial |
| DFX-F-0025 | Núcleo ejecutable sin interfaz gráfica (headless) | H, P | M2 | planned |
| DFX-F-0026 | Undo/redo transaccional del grafo como diseño de núcleo | F | M2 | partial |
| DFX-F-0027 | Sistema global de unidades físicas y escala de escena | F | M2 | planned |
| DFX-F-0028 | Notas, cajas de red, stickies y puntos de reruta | H | M2 | planned |
| DFX-F-0029 | Atributos en puntos | H | M3 | planned |
| DFX-F-0030 | Atributos en vértices (por esquina) | H | M3 | planned |
| DFX-F-0031 | Atributos en primitivas | H | M3 | planned |
| DFX-F-0032 | Atributos globales (detail) | H | M3 | planned |
| DFX-F-0033 | Aristas como dominio explícito de atributos | P | M3 | planned |
| DFX-F-0034 | Tipos de atributo: float, int, vector, matriz, string, arrays y diccionarios | H | M3 | planned |
| DFX-F-0035 | Grupos de puntos, vértices, primitivas y aristas | H | M3 | planned |
| DFX-F-0036 | Primitivas mixtas: polígonos, NURBS, Bézier, polilíneas, cuádricas, tetraedros, volúmenes, VDB | H | M3 | planned |
| DFX-F-0037 | Packed primitives y packed disk primitives (instanciación ligera) | H | M3 | planned |
| DFX-F-0038 | Agent primitives para multitudes | H | M3 | planned |
| DFX-F-0039 | Almacenamiento Structure of Arrays, tipado, con copy-on-write | P | M3 | planned |
| DFX-F-0040 | Índice espacial integrado (BVH, KD-tree) | P | M3 | planned |
| DFX-F-0041 | Representación intermedia común para todos los dominios | N | M3 | planned |
| DFX-F-0042 | Sistema de tipos universal: Geometry, Field, Tensor, Image, Audio, Video, Scene, Agent, Dataset, NeuralModel, CAD, Event, Stream, Table, Graph, Constraint, Function, Text | N | M3 | planned |
| DFX-F-0043 | Conversiones explícitas entre tipos de dominio | N | M3 | planned |
| DFX-F-0044 | Datos columnares compatibles con Apache Arrow | N | M3 | planned |
| DFX-F-0045 | Metadatos semánticos de atributo (posición, vector, normal, color) | H | M3 | planned |
| DFX-F-0046 | Gaussian splats como tipo de primitiva nativo | H22 | M3 | planned |
| DFX-F-0047 | Primitivas: box, sphere, grid, circle, tube, cone, torus, line, plane, sólidos platónicos | H | M3 | planned |
| DFX-F-0048 | Curvas: dibujo, resample, refine, carve, fillet, edición de puntos de control | H | M3 | planned |
| DFX-F-0049 | Transform, mirror, align, match size, center | H | M3 | planned |
| DFX-F-0050 | Deformadores: bend, twist, taper, lattice, path deform, wrinkle, smooth | H | M3 | planned |
| DFX-F-0051 | Extrusión poligonal, bevel e inset | H | M3 | planned |
| DFX-F-0052 | Subdivisión Catmull-Clark (OpenSubdiv) con creases | H | M3 | planned |
| DFX-F-0053 | Triangulación, triangulación 2D, divide, convexificar | H | M3 | planned |
| DFX-F-0054 | Remesh, PolyReduce y quad remesher | H | M3 | planned |
| DFX-F-0055 | Fuse, clean, dissolve y reparación de mallas (PolyDoctor) | H | M3 | planned |
| DFX-F-0056 | Reverse, facet y cálculo de normales | H | M3 | planned |
| DFX-F-0057 | Booleanos robustos y clip | H | M3 | planned |
| DFX-F-0058 | Sweep, loft/skin y revolve | H | M3 | planned |
| DFX-F-0059 | Ray, project y measure (área, perímetro, curvatura) | H | M3 | planned |
| DFX-F-0060 | PolyFill, PolyCap, PolyBridge, PolyStitch, PolyPatch | H | M3 | planned |
| DFX-F-0061 | Edición poligonal interactiva: split, knife, topobuild | H | M3 | planned |
| DFX-F-0062 | Herramientas de edge loops: straighten, flow, cusp | H | M3 | planned |
| DFX-F-0063 | Scatter aleatorio, Poisson y por densidad; scatter and align | H | M3 | planned |
| DFX-F-0064 | Copy to Points e instanciación guiada por atributos | H | M3 | planned |
| DFX-F-0065 | Pack, unpack y assemble | H | M3 | planned |
| DFX-F-0066 | Array, copy and transform | H | M3 | planned |
| DFX-F-0067 | Jitter, sort y resample | H | M3 | planned |
| DFX-F-0068 | Grupos por rango, normal, bounds, expresión; expand, combine, promote | H | M3 | planned |
| DFX-F-0069 | Blast, split, connectivity, partition | H | M3 | planned |
| DFX-F-0070 | Atributos: create, delete, rename, copy, transfer, promote, randomize, noise, blur, adjust, fade | H | M3 | planned |
| DFX-F-0071 | Atributos desde mapas, volúmenes y piezas | H | M3 | planned |
| DFX-F-0072 | Caché y tiempo: File Cache, TimeShift, TimeBlend, Trail | H | M3 | planned |
| DFX-F-0073 | Fractura y split Voronoi | H | M3 | planned |
| DFX-F-0074 | Convex hull y descomposición convexa | H | M3 | planned |
| DFX-F-0075 | Bound y bounding boxes orientadas | H | M3 | planned |
| DFX-F-0076 | Caminos más cortos y distancia geodésica | H | M3 | planned |
| DFX-F-0077 | Esqueletización y eje medial | H | M3 | planned |
| DFX-F-0078 | Retopología guiada | H | M3 | planned |
| DFX-F-0079 | Transferencia de topología sobre escaneos (Topo Transfer) | H | M3 | planned |
| DFX-F-0080 | Escultura y pintura de atributos en viewport | H | M3 | planned |
| DFX-F-0081 | Variantes por atributo al copiar (copy stamping) | H | M3 | planned |
| DFX-F-0082 | Generadores procedurales: rocas, daño de bordes, árboles, edificios | H | M3 | planned |
| DFX-F-0083 | Herramientas de carreteras y ciudades | H | M3 | planned |
| DFX-F-0084 | Nubes de puntos: importación, decimado, normales, reconstrucción de superficie | H | M3 | planned |
| DFX-F-0085 | Paneles planos desde curvas (patrones de costura) | H | M3 | planned |
| DFX-F-0086 | Texto y fuentes como geometría | H | M3 | planned |
| DFX-F-0087 | Trace: imagen a curvas | H | M3 | planned |
| DFX-F-0088 | Modelado nativo mediante SDF | N | M3 | planned |
| DFX-F-0089 | Edición de superficies implícitas | N | M3 | planned |
| DFX-F-0090 | Generación de microgeometría bajo demanda | N | M3 | planned |
| DFX-F-0091 | Lenguaje propio de expresiones ejecutado por elemento (PXL, equivalente a VEX) | P | M6 | planned |
| DFX-F-0092 | Wrangles sobre puntos, vértices, primitivas, detail y números | H | M6 | planned |
| DFX-F-0093 | Funciones de ruido: Perlin, simplex, Worley, curl, flow, alligator | H | M6 | planned |
| DFX-F-0094 | Consultas geométricas desde código: punto más cercano, distancia a superficie, intersección, coordenadas paramétricas | H | M6 | planned |
| DFX-F-0095 | Crear y destruir geometría desde código | H | M6 | planned |
| DFX-F-0096 | Consultas de nubes de puntos desde código | H | M6 | planned |
| DFX-F-0097 | Arrays, diccionarios y structs | H | M6 | planned |
| DFX-F-0098 | Matrices, cuaterniones y transformaciones | H | M6 | planned |
| DFX-F-0099 | Lectura de rampas y parámetros desde código | H | M6 | planned |
| DFX-F-0100 | Snippets que generan su propia interfaz de parámetros | H | M6 | planned |
| DFX-F-0101 | Programación visual (VOPs) que compila al mismo lenguaje | H | M6 | planned |
| DFX-F-0102 | Bibliotecas reutilizables de subredes visuales | H | M6 | planned |
| DFX-F-0103 | Nodos OpenCL para cómputo GPU escrito a mano | H | M6 | planned |
| DFX-F-0104 | Sintaxis de bindings automáticos para kernels GPU | H | M6 | planned |
| DFX-F-0105 | Pipeline de compilación: lexer, parser, AST, tipos, IR | P | M6 | planned |
| DFX-F-0106 | Backend CPU con LLVM y vectorización SIMD/ISPC | P | M6 | planned |
| DFX-F-0107 | Backend GPU con SPIR-V | P | M6 | planned |
| DFX-F-0108 | Fusión de kernels entre nodos del grafo | N | M6 | planned |
| DFX-F-0109 | Eliminación de código muerto y propagación de constantes | N | M6 | planned |
| DFX-F-0110 | Reutilización de buffers y eliminación de copias | N | M6 | planned |
| DFX-F-0111 | Compilación JIT | N | M6 | planned |
| DFX-F-0112 | Selección automática CPU/GPU | N | M6 | planned |
| DFX-F-0113 | Autotuning según el hardware | N | M6 | planned |
| DFX-F-0114 | Predicción del coste computacional | N | M6 | planned |
| DFX-F-0115 | Nodos y scripts Python dentro del grafo | H | M6 | planned |
| DFX-F-0116 | Sandbox de scripts | N | M6 | planned |
| DFX-F-0117 | Diferenciación automática del lenguaje (Enzyme) | N | M6 | planned |
| DFX-F-0118 | Heightfields: creación, ruido y capas | H | M12 | planned |
| DFX-F-0119 | Máscaras por altura, pendiente, curvatura, flujo y distancia | H | M12 | planned |
| DFX-F-0120 | Erosión hidráulica y térmica | H | M12 | planned |
| DFX-F-0121 | Erosión acelerada por GPU | H | M12 | planned |
| DFX-F-0122 | Terrazas y estratificación | H | M12 | planned |
| DFX-F-0123 | Distorsión, warp, blur y sharpen de terreno | H | M12 | planned |
| DFX-F-0124 | Proyección de geometría sobre el terreno | H | M12 | planned |
| DFX-F-0125 | Pintura interactiva de heightfields | H | M12 | planned |
| DFX-F-0126 | Distribución de vegetación sobre el terreno | H | M12 | planned |
| DFX-F-0127 | Recorte en tiles y exportación a paisajes de Unreal y Unity | H | M12 | planned |
| DFX-F-0128 | Conversión entre heightfield, malla y volumen | H | M12 | planned |
| DFX-F-0129 | Ríos, flujo y depósito de sedimentos | H | M12 | planned |
| DFX-F-0130 | Cuevas y salientes mediante terreno volumétrico | F | M12 | planned |
| DFX-F-0131 | Generación de planetas completos | N | M12 | planned |
| DFX-F-0132 | Terrenos de escala continental | N | M12 | planned |
| DFX-F-0133 | Coordenadas geográficas de alta precisión | N | M12 | planned |
| DFX-F-0134 | Streaming dinámico y generación de regiones bajo demanda | N | M12 | planned |
| DFX-F-0135 | Generación determinista por coordenadas | N | M12 | planned |
| DFX-F-0136 | Biomas y ecosistemas | N | M12 | planned |
| DFX-F-0137 | Sistemas climáticos | N | M12 | planned |
| DFX-F-0138 | Redes hidrográficas | N | M12 | planned |
| DFX-F-0139 | Océanos planetarios | N | M12 | planned |
| DFX-F-0140 | Tectónica de placas aproximada | N | M12 | planned |
| DFX-F-0141 | Ciudades e infraestructura urbana a gran escala | N | M12 | planned |
| DFX-F-0142 | Redes ferroviarias y de carreteras | N | M12 | planned |
| DFX-F-0143 | Ciclos de día y noche y estaciones del año | N | M12 | planned |
| DFX-F-0144 | Generación de interiores | N | M12 | planned |
| DFX-F-0145 | Mundos subterráneos | N | M12 | planned |
| DFX-F-0146 | Persistencia de las modificaciones del usuario sobre el mundo procedural | N | M12 | planned |
| DFX-F-0147 | Importación geoespacial GIS (GDAL) | N | M12 | planned |
| DFX-F-0148 | Streaming geoespacial (Cesium, 3D Tiles) | N | M12 | planned |
| DFX-F-0149 | Importación de LiDAR (LAS/LAZ) | P | M12 | planned |
| DFX-F-0150 | Wave Function Collapse para mapas y patrones | H | M12 | planned |
| DFX-F-0151 | Generación de mapas para videojuegos | P | M12 | planned |
| DFX-F-0152 | Volúmenes densos | H | M3 | planned |
| DFX-F-0153 | Volúmenes dispersos OpenVDB | H | M3 | planned |
| DFX-F-0154 | NanoVDB en GPU | H | M3 | planned |
| DFX-F-0155 | Malla a SDF y SDF a malla | H | M3 | planned |
| DFX-F-0156 | Booleanos y reshape de VDB: dilate, erode, smooth | H | M3 | planned |
| DFX-F-0157 | Volume noise, blur, sample, gradient, advect, resample | H | M3 | planned |
| DFX-F-0158 | Wrangles y VOPs sobre volúmenes | H | M3 | planned |
| DFX-F-0159 | Partículas a volumen | H | M3 | planned |
| DFX-F-0160 | Análisis: curvatura, laplaciano, divergencia | H | M3 | planned |
| DFX-F-0161 | Campos vectoriales y curl noise | H | M3 | planned |
| DFX-F-0162 | Activar, recortar y segmentar VDB | H | M3 | planned |
| DFX-F-0163 | Rasterizar atributos en volúmenes | H | M3 | planned |
| DFX-F-0164 | Visualización de volúmenes en viewport: cortes e isosuperficies | H | M3 | planned |
| DFX-F-0165 | Emisión desde geometría y volúmenes | H | M8 | planned |
| DFX-F-0166 | Fuerzas: gravedad, viento, drag, eje, curva, atracción | H | M8 | planned |
| DFX-F-0167 | Advección por campos de velocidad | H | M8 | planned |
| DFX-F-0168 | Colisiones con geometría y SDF | H | M8 | planned |
| DFX-F-0169 | Interacción partícula-partícula | H | M8 | planned |
| DFX-F-0170 | Nacimiento, replicación y muerte por edad | H | M8 | planned |
| DFX-F-0171 | Streams y grupos de partículas | H | M8 | planned |
| DFX-F-0172 | Granulares por PBD (grains) | H | M8 | planned |
| DFX-F-0173 | Orientación y giro de partículas | H | M8 | planned |
| DFX-F-0174 | Wrangles dentro del solver | H | M8 | planned |
| DFX-F-0175 | Flocking y steering | H | M8 | planned |
| DFX-F-0176 | Instanciado de geometría sobre partículas | H | M8 | planned |
| DFX-F-0177 | Partículas en GPU | H | M8 | planned |
| DFX-F-0178 | Sprites y motion blur por velocidad | H | M8 | planned |
| DFX-F-0179 | Trails y conexiones entre partículas | H | M8 | planned |
| DFX-F-0180 | Partículas guiadas por curvas | H | M8 | planned |
| DFX-F-0181 | Solver de cuerpos rígidos basado en Bullet | H | M8 | planned |
| DFX-F-0182 | Solver RBD propio de mayor precisión | H | M8 | planned |
| DFX-F-0183 | Packed RBD para miles de piezas | H | M8 | planned |
| DFX-F-0184 | Fractura por material: concreto, vidrio, madera | H | M8 | planned |
| DFX-F-0185 | Detalle interior en las caras de fractura | H | M8 | planned |
| DFX-F-0186 | Restricciones: glue, hard, soft, cone twist, pin | H | M8 | planned |
| DFX-F-0187 | Redes de restricciones con rotura por umbral | H | M8 | planned |
| DFX-F-0188 | Activación por evento o por atributo | H | M8 | planned |
| DFX-F-0189 | Debris y polvo secundarios | H | M8 | planned |
| DFX-F-0190 | Formas de colisión compuestas y convexas | H | M8 | planned |
| DFX-F-0191 | Solver RBD dentro del contexto de geometría | H | M8 | planned |
| DFX-F-0192 | Destrucción dirigida artísticamente | H | M8 | planned |
| DFX-F-0193 | Exportación de destrucción a motores de juego mediante huesos | H | M8 | planned |
| DFX-F-0194 | Motion blur de deformación multi-segmento para RBD en render | H22 | M8 | planned |
| DFX-F-0195 | Dinámica ragdoll | H | M8 | planned |
| DFX-F-0196 | Solver Pyro sobre grillas dispersas | H | M8 | planned |
| DFX-F-0197 | Campos de densidad, temperatura, velocidad, llama y divergencia | H | M8 | planned |
| DFX-F-0198 | Modelo de combustión | H | M8 | planned |
| DFX-F-0199 | Turbulencia, disturbance y shredding | H | M8 | planned |
| DFX-F-0200 | Fuentes de emisión desde geometría | H | M8 | planned |
| DFX-F-0201 | Explosiones | H | M8 | planned |
| DFX-F-0202 | Modelado procedural de nubes | H | M8 | planned |
| DFX-F-0203 | Simulación de nubes | H | M8 | planned |
| DFX-F-0204 | Pyro 2D/3D acelerado por GPU en el contexto de imagen | H22 | M8 | planned |
| DFX-F-0205 | Solver de flujo 2D en imágenes | H | M8 | planned |
| DFX-F-0206 | Upres de simulaciones | H | M8 | planned |
| DFX-F-0207 | Simulaciones guiadas por una versión de baja resolución | H | M8 | planned |
| DFX-F-0208 | Clustering de simulaciones | H | M8 | planned |
| DFX-F-0209 | Colisiones con objetos en movimiento | H | M8 | planned |
| DFX-F-0210 | Shading volumétrico de Pyro | H | M8 | planned |
| DFX-F-0211 | Post-proceso: resample y compresión de VDB | H | M8 | planned |
| DFX-F-0212 | Presets: fuego, explosión, estela, burst | H | M8 | planned |
| DFX-F-0213 | Solver FLIP | H | M8 | planned |
| DFX-F-0214 | Transferencia APIC | H | M8 | planned |
| DFX-F-0215 | FLIP de banda estrecha (narrow band) | H | M8 | planned |
| DFX-F-0216 | Viscosidad variable | H | M8 | planned |
| DFX-F-0217 | Tensión superficial | H | M8 | planned |
| DFX-F-0218 | Whitewater: espuma, burbujas, spray | H | M8 | planned |
| DFX-F-0219 | Espectros y evaluación de océanos | H | M8 | planned |
| DFX-F-0220 | Estelas, barcos y espuma oceánica | H | M8 | planned |
| DFX-F-0221 | Océanos guiados | H | M8 | planned |
| DFX-F-0222 | Mallado de superficies desde partículas | H | M8 | planned |
| DFX-F-0223 | Fluidos multifase o de múltiples densidades | H | M8 | planned |
| DFX-F-0224 | Interacción bidireccional fluido–sólido | H | M8 | planned |
| DFX-F-0225 | Fluidos de partículas tipo SPH | H | M8 | planned |
| DFX-F-0226 | Solver de aguas someras (shallow water) | H | M8 | planned |
| DFX-F-0227 | Colisiones VDB desde geometría animada | H | M8 | planned |
| DFX-F-0228 | Fuentes y sumideros de fluido | H | M8 | planned |
| DFX-F-0229 | Telas con Vellum | H | M8 | planned |
| DFX-F-0230 | Cuerpos blandos (tetraedros y struts) | H | M8 | planned |
| DFX-F-0231 | Dinámica de pelo con Vellum | H | M8 | planned |
| DFX-F-0232 | Granulares con Vellum | H | M8 | planned |
| DFX-F-0233 | Fluidos con Vellum | H | M8 | planned |
| DFX-F-0234 | Restricciones: distancia, flexión, presión, glue, stitch, pin, attach, weld, tear | H | M8 | planned |
| DFX-F-0235 | Drapeado y patrones de costura | H | M8 | planned |
| DFX-F-0236 | Rest blend y edición de restricciones en simulación | H | M8 | planned |
| DFX-F-0237 | Base XPBD propia para todos los solvers de restricciones | P | M8 | planned |
| DFX-F-0238 | MPM: nieve, barro, arena, metal, gelatina | H | M8 | planned |
| DFX-F-0239 | MPM en GPU sobre OpenCL y NanoVDB | H | M8 | planned |
| DFX-F-0240 | MPM con fractura y post-procesado | H | M8 | planned |
| DFX-F-0241 | Sólidos deformables por elementos finitos (FEM) | H | M8 | planned |
| DFX-F-0242 | Músculos y tejidos (equivalente a OTiS) | H | M8 | planned |
| DFX-F-0243 | Capas anatómicas: músculo, fascia, grasa, piel | H | M8 | planned |
| DFX-F-0244 | Simulación de cables y alambres | H | M8 | planned |
| DFX-F-0245 | Jiggle y deformación secundaria | H | M8 | planned |
| DFX-F-0246 | Auto-colisión de telas | H | M8 | planned |
| DFX-F-0247 | Plantado y peinado de guías | H | M8 | planned |
| DFX-F-0248 | Modificadores: bend, clump, frizz, curl | H | M8 | planned |
| DFX-F-0249 | Interpolación de pelo desde guías | H | M8 | planned |
| DFX-F-0250 | Plumas | H | M8 | planned |
| DFX-F-0251 | Grooms procedurales reutilizables entre personajes | H | M8 | planned |
| DFX-F-0252 | Captura del groom a piel deformada | H | M8 | planned |
| DFX-F-0253 | Procedural de pelo en render USD | H | M8 | planned |
| DFX-F-0254 | Hair cards para videojuegos | H | M8 | planned |
| DFX-F-0255 | Pintura de densidad y atributos de groom | H | M8 | planned |
| DFX-F-0256 | Clumping multinivel | H | M8 | planned |
| DFX-F-0257 | Retargeting de grooms | H22 | M8 | planned |
| DFX-F-0258 | Esqueletos procedurales (KineFX) | H | M7 | planned |
| DFX-F-0259 | Captura de piel: biharmónica y por proximidad | H | M7 | planned |
| DFX-F-0260 | Deformación lineal y por cuaterniones duales | H | M7 | planned |
| DFX-F-0261 | Retargeting de animación entre esqueletos | H | M7 | planned |
| DFX-F-0262 | Motion clips y mezcla de clips | H | M7 | planned |
| DFX-F-0263 | IK de cuerpo completo | H | M7 | planned |
| DFX-F-0264 | Grafos de rig ejecutables (APEX) | H | M7 | planned |
| DFX-F-0265 | Componentes de autorig | H | M7 | planned |
| DFX-F-0266 | Animación directa en el viewport | H | M7 | planned |
| DFX-F-0267 | Plantillas de rig reutilizables | H22 | M7 | planned |
| DFX-F-0268 | Pipeline automatizado de personajes bípedos con estandarización de esqueletos | H22 | M7 | planned |
| DFX-F-0269 | Set driven keys procedurales | H22 | M7 | planned |
| DFX-F-0270 | Herramientas de depuración de rigs | H22 | M7 | planned |
| DFX-F-0271 | Blendshapes | H | M7 | planned |
| DFX-F-0272 | Deformador entrenado por ML | H | M7 | planned |
| DFX-F-0273 | Importación y limpieza de captura de movimiento | H | M7 | planned |
| DFX-F-0274 | Bloqueo de pies y adaptación al terreno | H | M7 | planned |
| DFX-F-0275 | Física de cuerpo completo y transición ragdoll–animación | H | M7 | planned |
| DFX-F-0276 | Rigging facial | H | M7 | planned |
| DFX-F-0277 | Rigs para Gaussian splats | H22 | M7 | planned |
| DFX-F-0278 | Creación de rigs mediante instrucciones en lenguaje natural | N | M7 | planned |
| DFX-F-0279 | Capas de animación | H | M7 | planned |
| DFX-F-0280 | Restricciones de animación: parent, look-at, path | H | M7 | planned |
| DFX-F-0281 | Canales desde animación, audio y dispositivos | H | M12 | planned |
| DFX-F-0282 | Filtros: lag, spring, jiggle, smooth | H | M12 | planned |
| DFX-F-0283 | Operaciones matemáticas y expresiones sobre canales | H | M12 | planned |
| DFX-F-0284 | Entrada de audio, espectro y detección de beats | H | M12 | planned |
| DFX-F-0285 | MIDI, OSC y dispositivos de entrada | H | M12 | planned |
| DFX-F-0286 | Streaming de captura de movimiento en vivo | H | M12 | planned |
| DFX-F-0287 | IK basada en canales | H | M12 | planned |
| DFX-F-0288 | Exportación de canales a parámetros | H | M12 | planned |
| DFX-F-0289 | Resample, trim, shift y stretch | H | M12 | planned |
| DFX-F-0290 | Generadores de ondas, ruido y keyframes | H | M12 | planned |
| DFX-F-0291 | Secuenciado y mezcla de canales | H | M12 | planned |
| DFX-F-0292 | Dinámica sobre canales | H | M12 | planned |
| DFX-F-0293 | Comunicación de canales por red (pipes) | H | M12 | planned |
| DFX-F-0294 | Definición de agentes | H | M12 | planned |
| DFX-F-0295 | Clips y transiciones de agentes | H | M12 | planned |
| DFX-F-0296 | Solver de multitudes | H | M12 | planned |
| DFX-F-0297 | Máquinas de estado | H | M12 | planned |
| DFX-F-0298 | Evitación de obstáculos | H | M12 | planned |
| DFX-F-0299 | Adaptación al terreno | H | M12 | planned |
| DFX-F-0300 | Navegación y búsqueda de caminos | H | M12 | planned |
| DFX-F-0301 | Multitudes con ragdoll | H | M12 | planned |
| DFX-F-0302 | Capas, vestuario y variación de agentes | H | M12 | planned |
| DFX-F-0303 | Multitudes a USD y render | H | M12 | planned |
| DFX-F-0304 | Flocking y boids | H | M12 | planned |
| DFX-F-0305 | Agentes con memoria espacial | N | M12 | planned |
| DFX-F-0306 | Percepción visual y auditiva | N | M12 | planned |
| DFX-F-0307 | Necesidades, objetivos y planificación de acciones | N | M12 | planned |
| DFX-F-0308 | Aprendizaje por refuerzo | N | M12 | planned |
| DFX-F-0309 | Árboles de comportamiento | N | M12 | planned |
| DFX-F-0310 | Comunicación y cooperación entre agentes | N | M12 | planned |
| DFX-F-0311 | Modelos de lenguaje opcionales para agentes | N | M12 | planned |
| DFX-F-0312 | Simulación de tráfico urbano | N | M12 | planned |
| DFX-F-0313 | Evacuaciones y logística | N | M12 | planned |
| DFX-F-0314 | Exportación de comportamiento de NPC a motores de juego | N | M12 | planned |
| DFX-F-0315 | Desplegado, aplanado y layout de UV | H | M7 | planned |
| DFX-F-0316 | Proyecciones UV planar, cilíndrica y triplanar | H | M7 | planned |
| DFX-F-0317 | Costuras UV automáticas | H | M7 | planned |
| DFX-F-0318 | UDIMs | H | M7 | planned |
| DFX-F-0319 | Transferencia de UV | H | M7 | planned |
| DFX-F-0320 | Bakeo de texturas (normales, AO, curvatura, color) | H | M7 | planned |
| DFX-F-0321 | Preparación automática de bakeo (Bake Pre-Process) | H22 | M7 | planned |
| DFX-F-0322 | Editor de materiales para el render | H | M7 | planned |
| DFX-F-0323 | MaterialX ampliado: flakes, curvatura y AO | H22 | M7 | planned |
| DFX-F-0324 | Shaders en Open Shading Language | P | M7 | planned |
| DFX-F-0325 | Asignación de materiales por atributo | H | M7 | planned |
| DFX-F-0326 | Redes de shaders compartidas entre render CPU y GPU | H | M7 | planned |
| DFX-F-0327 | Color de vértice y pintura de máscaras | H | M7 | planned |
| DFX-F-0328 | Materiales espectrales | N | M7 | planned |
| DFX-F-0329 | Materiales PBR desde una referencia visual mediante IA | N | M7 | planned |
| DFX-F-0330 | Extracción de materiales de escaneos | N | M7 | planned |
| DFX-F-0331 | Motor de imagen GPU (equivalente a Copernicus) | H | M9 | planned |
| DFX-F-0332 | Ruido y patrones 2D/3D | H | M9 | planned |
| DFX-F-0333 | Composición por capas: over, blend, merge | H | M9 | planned |
| DFX-F-0334 | Corrección de color con OpenColorIO | H | M9 | planned |
| DFX-F-0335 | Filtros: blur, bordes, morfológicos | H | M9 | planned |
| DFX-F-0336 | Composición rápida sobre el render (slap comp) | H | M9 | planned |
| DFX-F-0337 | Texturas PBR procedurales completas | H22 | M9 | planned |
| DFX-F-0338 | Síntesis de texturas | H22 | M9 | planned |
| DFX-F-0339 | Generación de patrones | H22 | M9 | planned |
| DFX-F-0340 | Imagen a SDF y mapas de altura | H | M9 | planned |
| DFX-F-0341 | Reacción-difusión 2D | H | M9 | planned |
| DFX-F-0342 | Stamp y scatter 2D | H | M9 | planned |
| DFX-F-0343 | Secuencias de imagen y retiming | H | M9 | planned |
| DFX-F-0344 | Keying y distorsión de lente | H | M9 | planned |
| DFX-F-0345 | Denoise de imagen | H | M9 | planned |
| DFX-F-0346 | Bakeo de geometría a imagen dentro del grafo | H | M9 | planned |
| DFX-F-0347 | Vista previa de texturas en vivo en el viewport | H | M9 | planned |
| DFX-F-0348 | Comparación de renders e imágenes (A/B, wipe) | H | M9 | planned |
| DFX-F-0349 | Contexto de escena basado en USD (equivalente a Solaris/LOPs) | H | M7 | planned |
| DFX-F-0350 | Composición: layers, references, payloads, variants | H | M7 | planned |
| DFX-F-0351 | Layout e instancing painter | H | M7 | planned |
| DFX-F-0352 | Herramientas de iluminación y light mixer | H | M7 | planned |
| DFX-F-0353 | Asignación y linkeo de materiales | H | M7 | planned |
| DFX-F-0354 | Viewport con delegados Hydra | H | M7 | planned |
| DFX-F-0355 | Render settings, products y vars | H | M7 | planned |
| DFX-F-0356 | Constructor de componentes USD | H | M7 | planned |
| DFX-F-0357 | Galería de assets | H | M7 | planned |
| DFX-F-0358 | Flujos USD directamente desde el contexto de geometría | H22 | M7 | planned |
| DFX-F-0359 | Point instancers | H | M7 | planned |
| DFX-F-0360 | Edición y poda de propiedades | H | M7 | planned |
| DFX-F-0361 | Cámaras y luces USD | H | M7 | planned |
| DFX-F-0362 | Árbol del scene graph | H | M7 | planned |
| DFX-F-0363 | Collections | H | M7 | planned |
| DFX-F-0364 | Scripting Python sobre el stage | H | M7 | planned |
| DFX-F-0365 | Path tracer CPU (equivalente a Karma CPU) | H | M9 | planned |
| DFX-F-0366 | Path tracer híbrido CPU+GPU (equivalente a Karma XPU) | H | M9 | planned |
| DFX-F-0367 | Iluminación global unificada | H | M9 | planned |
| DFX-F-0368 | Shading MaterialX | H | M9 | planned |
| DFX-F-0369 | Render volumétrico de mayor calidad | H22 | M9 | planned |
| DFX-F-0370 | Pelo y curvas | H | M9 | planned |
| DFX-F-0371 | Motion blur y deformation blur | H | M9 | planned |
| DFX-F-0372 | Profundidad de campo | H | M9 | planned |
| DFX-F-0373 | AOVs y light path expressions | H | M9 | planned |
| DFX-F-0374 | Denoising (Open Image Denoise, OptiX) | H | M9 | planned |
| DFX-F-0375 | Cryptomatte | H | M9 | planned |
| DFX-F-0376 | Light linking | H | M9 | planned |
| DFX-F-0377 | Instanciado masivo en render | H | M9 | planned |
| DFX-F-0378 | Displacement y subdivisión en tiempo de render | H | M9 | planned |
| DFX-F-0379 | Render de Gaussian splats | H22 | M9 | planned |
| DFX-F-0380 | Lens shaders | H | M9 | planned |
| DFX-F-0381 | Render interactivo progresivo (IPR) | H | M9 | planned |
| DFX-F-0382 | Salida a EXR multicapa | H | M9 | planned |
| DFX-F-0383 | Render desde línea de comandos | H | M9 | planned |
| DFX-F-0384 | Integración con granjas de render | H | M9 | planned |
| DFX-F-0385 | Render híbrido neuronal y tradicional | N | M9 | planned |
| DFX-F-0386 | Renderizado foveado | N | M9 | planned |
| DFX-F-0387 | Texturas virtuales | N | M9 | planned |
| DFX-F-0388 | Delegados Hydra de terceros (Cycles, RenderMan, Arnold) | P | M9 | planned |
| DFX-F-0389 | Backend de render tradicional tipo Mantra (en retirada; no recomendado replicar) | H | M9 | planned |
| DFX-F-0390 | Grafo de tareas con work items (equivalente a PDG/TOPs) | H | M7 | planned |
| DFX-F-0391 | Partición y fusión de work items | H | M7 | planned |
| DFX-F-0392 | Wedging: barridos de parámetros | H | M7 | planned |
| DFX-F-0393 | Schedulers locales y de granja (HQueue, Deadline, Tractor) | H | M7 | planned |
| DFX-F-0394 | Ejecución de nodos de salida desde el grafo de tareas | H | M7 | planned |
| DFX-F-0395 | Procesadores Python personalizados | H | M7 | planned |
| DFX-F-0396 | Service blocks: procesos persistentes reutilizables | H | M7 | planned |
| DFX-F-0397 | Caché de work items por hash | H | M7 | planned |
| DFX-F-0398 | Reintentos y tolerancia a fallos | H | M7 | planned |
| DFX-F-0399 | Nodos de vídeo e imagen (ffmpeg, ImageMagick) | H | M7 | planned |
| DFX-F-0400 | Bucles de feedback entre tareas | H | M7 | planned |
| DFX-F-0401 | Pipelines guiados por datos (CSV, JSON, SQL) | H | M7 | planned |
| DFX-F-0402 | Distribución de tareas entre CPU, GPU y otros equipos de la red | N | M7 | planned |
| DFX-F-0403 | Balanceo de carga y planificación por memoria disponible | N | M7 | planned |
| DFX-F-0404 | Checkpoints distribuidos | N | M7 | planned |
| DFX-F-0405 | Reutilización de cachés remotas | N | M7 | planned |
| DFX-F-0406 | Recursos cloud opcionales | N | M7 | planned |
| DFX-F-0407 | Gestor de granja propio (equivalente a HQueue) | H | M7 | planned |
| DFX-F-0408 | Simulaciones distribuidas por regiones | H | M7 | planned |
| DFX-F-0409 | Salidas a geometría, Alembic, USD, FBX e imágenes | H | M7 | planned |
| DFX-F-0410 | Comunicación distribuida con gRPC | P | M7 | planned |
| DFX-F-0411 | Empaquetar una subred como asset reutilizable (equivalente a HDA) | H | M7 | planned |
| DFX-F-0412 | Editor de la interfaz de parámetros del asset | H | M7 | planned |
| DFX-F-0413 | Versionado de assets | H | M7 | planned |
| DFX-F-0414 | Namespaces | H | M7 | planned |
| DFX-F-0415 | Ayuda embebida por asset | H | M7 | planned |
| DFX-F-0416 | Herramientas de shelf generadas desde assets | H | M7 | planned |
| DFX-F-0417 | Módulos Python dentro del asset | H | M7 | planned |
| DFX-F-0418 | Estados de viewport y manipuladores personalizados | H | M7 | planned |
| DFX-F-0419 | Sistema de paquetes y bibliotecas | H | M7 | planned |
| DFX-F-0420 | Ecosistema de herramientas comunitarias (equivalente a SideFX Labs) | H | M7 | planned |
| DFX-F-0421 | Marketplace abierto de nodos, solvers, materiales y modelos | N | M7 | planned |
| DFX-F-0422 | Firmas digitales de paquetes | N | M7 | planned |
| DFX-F-0423 | Pruebas automatizadas por paquete | N | M7 | planned |
| DFX-F-0424 | Permisos y ejecución aislada en WebAssembly | N | M7 | planned |
| DFX-F-0425 | Dependencias versionadas y compatibilidad declarada | N | M7 | planned |
| DFX-F-0426 | Documentación y benchmarks por paquete | N | M7 | planned |
| DFX-F-0427 | Exportación de procedimientos como bibliotecas | N | M7 | planned |
| DFX-F-0428 | API Python completa (equivalente a HOM) | H | M13 | planned |
| DFX-F-0429 | SDK nativo C++ (equivalente a HDK) | H | M13 | planned |
| DFX-F-0430 | Runtime embebible (equivalente a Houdini Engine) | H | M13 | planned |
| DFX-F-0431 | Plugins para Unreal, Unity, Maya, 3ds Max y Blender | H | M13 | planned |
| DFX-F-0432 | Sincronización de sesión interactiva con aplicaciones anfitrionas | H | M13 | planned |
| DFX-F-0433 | API C estable | P | M13 | planned |
| DFX-F-0434 | Bindings con pybind11 | P | M13 | planned |
| DFX-F-0435 | API de plugins versionada | P | M13 | planned |
| DFX-F-0436 | API remota de ejecución | N | M13 | planned |
| DFX-F-0437 | Grafos ejecutables desde otros lenguajes | N | M13 | planned |
| DFX-F-0438 | Servidor web embebido | H | M13 | planned |
| DFX-F-0439 | Utilidades de línea de comandos independientes | H | M13 | planned |
| DFX-F-0440 | Builds con Python 3.11 y bindings de OpenEXR e Imath | H22 | M13 | planned |
| DFX-F-0441 | Plugin para Godot | F | M13 | planned |
| DFX-F-0442 | Entrenamiento de modelos ML dentro del grafo | H | M10 | planned |
| DFX-F-0443 | Inferencia ONNX en geometría e imágenes | H | M10 | planned |
| DFX-F-0444 | Generación de datos sintéticos para entrenamiento | H | M10 | planned |
| DFX-F-0445 | Aproximaciones neuronales de simulaciones | H | M10 | planned |
| DFX-F-0446 | Denoising y upscaling por ML | H | M10 | planned |
| DFX-F-0447 | Texto a grafos procedurales editables | N | M10 | planned |
| DFX-F-0448 | Imagen a procedimiento geométrico | N | M10 | planned |
| DFX-F-0449 | Boceto a modelo paramétrico | N | M10 | planned |
| DFX-F-0450 | Vídeo a escena animada | N | M10 | planned |
| DFX-F-0451 | Generación automática de operadores | N | M10 | planned |
| DFX-F-0452 | Generación de código PXL y Python | N | M10 | planned |
| DFX-F-0453 | Reparación automática de grafos | N | M10 | planned |
| DFX-F-0454 | Detección de nodos redundantes | N | M10 | planned |
| DFX-F-0455 | Explicación de procedimientos complejos | N | M10 | planned |
| DFX-F-0456 | Documentación automática | N | M10 | planned |
| DFX-F-0457 | Reconstrucción de geometría incompleta | N | M10 | planned |
| DFX-F-0458 | Asistente de simulaciones físicas | N | M10 | planned |
| DFX-F-0459 | Optimización automática de parámetros | N | M10 | planned |
| DFX-F-0460 | Modelos locales y offline | N | M10 | planned |
| DFX-F-0461 | Integración opcional de modelos externos | N | M10 | planned |
| DFX-F-0462 | Entrenamiento de modelos personalizados por el usuario | H, N | M10 | planned |
| DFX-F-0463 | Validación del código generado | N | M10 | planned |
| DFX-F-0464 | Aprobación y reversión de cambios hechos por IA | N | M10 | planned |
| DFX-F-0465 | API estructurada de grafos para que la IA opere sin simular ratón y teclado | N | M10 | planned |
| DFX-F-0466 | Búsqueda automática de arquitecturas de grafos | N | M10 | planned |
| DFX-F-0467 | Compresión de procedimientos redundantes | N | M10 | planned |
| DFX-F-0468 | Sustitución automática de solvers por aproximaciones neuronales | N | M10 | planned |
| DFX-F-0469 | Representaciones neuronales editables | N | M10 | planned |
| DFX-F-0470 | Compresión neuronal de assets | N | M10 | planned |
| DFX-F-0471 | Macros aprendidas de las acciones del usuario | N | M10 | planned |
| DFX-F-0472 | Búsqueda de operadores por intención | N | M10 | planned |
| DFX-F-0473 | Corpus abierto de grafos de ejemplo para entrenar y evaluar la IA | F | M10 | planned |
| DFX-F-0474 | Motor procedural inverso: del resultado deseado a los parámetros | N | M10 | planned |
| DFX-F-0475 | Simulaciones físicas diferenciables | N | M10 | planned |
| DFX-F-0476 | Métodos adjuntos | N | M10 | planned |
| DFX-F-0477 | Optimizadores numéricos integrados | N | M10 | planned |
| DFX-F-0478 | Algoritmos evolutivos (motor Darwin) | N | M10 | planned |
| DFX-F-0479 | Optimización multiobjetivo | N | M10 | planned |
| DFX-F-0480 | Pesos de objetivos ajustables por el usuario | N | M10 | planned |
| DFX-F-0481 | Ranking de diseños por métricas simuladas | N | M10 | planned |
| DFX-F-0482 | Restricciones como tipo de dato, resueltas con Z3 u OR-Tools | N | M10 | planned |
| DFX-F-0483 | División de geometría en clusters | N | M11 | planned |
| DFX-F-0484 | Jerarquías de nivel de detalle | N | M11 | planned |
| DFX-F-0485 | Carga bajo demanda | N | M11 | planned |
| DFX-F-0486 | Compresión geométrica | N | M11 | planned |
| DFX-F-0487 | Procesamiento fuera de RAM (out-of-core) | N | M11 | planned |
| DFX-F-0488 | Streaming desde NVMe | N | M11 | planned |
| DFX-F-0489 | Selección de detalle según la cámara | N | M11 | planned |
| DFX-F-0490 | Culling acelerado por GPU | N | M11 | planned |
| DFX-F-0491 | Instanciación masiva | H, N | M11 | planned |
| DFX-F-0492 | Edición localizada de regiones | N | M11 | planned |
| DFX-F-0493 | Reconstrucción procedural de detalle | N | M11 | planned |
| DFX-F-0494 | Escenas de miles de millones de polígonos virtuales como objetivo | N | M11 | planned |
| DFX-F-0495 | Generación de LODs para videojuegos | H | M11 | planned |
| DFX-F-0496 | Sólidos B-Rep exactos | N | M12 | planned |
| DFX-F-0497 | NURBS de precisión CAD | N | M12 | planned |
| DFX-F-0498 | Sketcher con restricciones geométricas y dimensionales | N | M12 | planned |
| DFX-F-0499 | Ensamblajes con articulaciones y tolerancias | N | M12 | planned |
| DFX-F-0500 | CAE: análisis estructural y térmico | N | M12 | planned |
| DFX-F-0501 | CFD de ingeniería | N | M12 | planned |
| DFX-F-0502 | CAM: trayectorias de fabricación | N | M12 | planned |
| DFX-F-0503 | Impresión 3D: soportes, slicing y estructuras internas | N | M12 | planned |
| DFX-F-0504 | Metrología y comparación dimensional | N | M12 | planned |
| DFX-F-0505 | Optimización topológica | N | M12 | planned |
| DFX-F-0506 | BIM: modelado arquitectónico semántico | N | M12 | planned |
| DFX-F-0507 | Exportación STEP, IGES, IFC y 3MF | N | M12 | planned |
| DFX-F-0508 | Núcleo CAD sobre Open CASCADE | N | M12 | planned |
| DFX-F-0509 | Validación de mallas para fabricación: estanqueidad, espesor mínimo | N | M12 | planned |
| DFX-F-0510 | Térmica: conducción, convección y radiación | N | M12 | planned |
| DFX-F-0511 | Campos eléctricos y electromagnéticos | N | M12 | planned |
| DFX-F-0512 | Acústica: propagación y reflexión del sonido | N | M12 | planned |
| DFX-F-0513 | Química: reacciones y difusión | N | M12 | planned |
| DFX-F-0514 | Clima: temperatura, humedad y precipitación | N | M12 | planned |
| DFX-F-0515 | Geología: sedimentación y procesos geológicos | N | M12 | planned |
| DFX-F-0516 | Óptica: lentes y difracción | N | M12 | planned |
| DFX-F-0517 | Estructural: esfuerzos, deformaciones y fatiga | N | M12 | planned |
| DFX-F-0518 | Flujo compresible e incompresible de ingeniería | N | M12 | planned |
| DFX-F-0519 | Materiales granulares de ingeniería | N | M12 | planned |
| DFX-F-0520 | Fluidos en medios porosos | N | M12 | planned |
| DFX-F-0521 | Crecimiento y difusión biológica | N | M12 | planned |
| DFX-F-0522 | Vehículos y redes de transporte | N | M12 | planned |
| DFX-F-0523 | Robótica: actuadores, sensores y control | N | M12 | planned |
| DFX-F-0524 | Redes energéticas y transferencia de energía | N | M12 | planned |
| DFX-F-0525 | Distinción explícita entre simulación artística y validada | N | M12 | planned |
| DFX-F-0526 | Integración con Gmsh, FEniCSx, OpenFOAM, MuJoCo y ROS 2 | N | M12 | planned |
| DFX-F-0527 | Crecimiento de plantas según luz, agua, suelo y competencia | N | M12 | planned |
| DFX-F-0528 | Raíces | N | M12 | planned |
| DFX-F-0529 | Micelio | N | M12 | planned |
| DFX-F-0530 | Colonias celulares | N | M12 | planned |
| DFX-F-0531 | Autómatas celulares | N | M12 | planned |
| DFX-F-0532 | Reacción-difusión 3D | N | M12 | planned |
| DFX-F-0533 | Evolución genética | N | M12 | planned |
| DFX-F-0534 | Selección natural | N | M12 | planned |
| DFX-F-0535 | Competencia por recursos | N | M12 | planned |
| DFX-F-0536 | Reproducción y mutaciones | N | M12 | planned |
| DFX-F-0537 | Ecosistemas simulados | N | M12 | planned |
| DFX-F-0538 | Redes neuronales evolutivas | N | M12 | planned |
| DFX-F-0539 | Organismos artificiales | N | M12 | planned |
| DFX-F-0540 | L-systems para estructuras ramificadas | H | M12 | planned |
| DFX-F-0541 | Gaussian splats nativos: crear, editar, reiluminar, riggear, animar y renderizar | H22 | M12 | planned |
| DFX-F-0542 | Fotogrametría | N | M12 | planned |
| DFX-F-0543 | Reconstrucción desde vídeo | N | M12 | planned |
| DFX-F-0544 | SLAM | N | M12 | planned |
| DFX-F-0545 | Integración de LiDAR | N | M12 | planned |
| DFX-F-0546 | Neural Radiance Fields | N | M12 | planned |
| DFX-F-0547 | Estimación de profundidad | N | M12 | planned |
| DFX-F-0548 | Reconstrucción de cámaras | N | M12 | planned |
| DFX-F-0549 | Segmentación semántica 3D | N | M12 | planned |
| DFX-F-0550 | Eliminación de objetos escaneados | N | M12 | planned |
| DFX-F-0551 | Reconstrucción de zonas faltantes | N | M12 | planned |
| DFX-F-0552 | Conversión de escaneos a CAD | N | M12 | planned |
| DFX-F-0553 | Estimación de iluminación | N | M12 | planned |
| DFX-F-0554 | Generación de colisiones desde escaneos | N | M12 | planned |
| DFX-F-0555 | Espacios reales a escenas editables con paredes, puertas y objetos como entidades | N | M12 | planned |
| DFX-F-0556 | Gemelos digitales conectados a sensores | N | M12 | planned |
| DFX-F-0557 | Conversión entre mallas, vóxeles y splats | N | M12 | planned |
| DFX-F-0558 | Procesamiento de nubes de puntos (Open3D, COLMAP) | N | M12 | planned |
| DFX-F-0559 | Matchmove y tracking de cámara | F | M12 | planned |
| DFX-F-0560 | Bifurcar una simulación en cualquier instante | N | M12 | planned |
| DFX-F-0561 | Historial compartido hasta el punto de bifurcación | N | M12 | planned |
| DFX-F-0562 | Comparación de resultados entre ramas | N | M12 | planned |
| DFX-F-0563 | Modificación de eventos pasados con recálculo selectivo | N | M12 | planned |
| DFX-F-0564 | Ejecución de ramas en paralelo | N | M12 | planned |
| DFX-F-0565 | Análisis estadístico de resultados | N | M12 | planned |
| DFX-F-0566 | Registros de eventos para reproducir simulaciones | N | M12 | planned |
| DFX-F-0567 | Checkpoints de simulación y reanudación | H | M12 | planned |
| DFX-F-0568 | Formato de proyecto textual y diffable a nivel de nodo | N | M11 | planned |
| DFX-F-0569 | Commits de procedimientos | N | M11 | planned |
| DFX-F-0570 | Ramas de desarrollo | N | M11 | planned |
| DFX-F-0571 | Comparación visual de grafos | N | M11 | planned |
| DFX-F-0572 | Merge de nodos | N | M11 | planned |
| DFX-F-0573 | Resolución de conflictos | N | M11 | planned |
| DFX-F-0574 | Versionado de parámetros | N | M11 | planned |
| DFX-F-0575 | Revisión de cambios | N | M11 | planned |
| DFX-F-0576 | Restauración selectiva | N | M11 | planned |
| DFX-F-0577 | Dependencias bloqueadas por versión | N | M11 | planned |
| DFX-F-0578 | Cachés y assets grandes con almacenamiento direccionado por contenido | N | M11 | planned |
| DFX-F-0579 | Reproducción exacta de proyectos antiguos | N | M11 | planned |
| DFX-F-0580 | Registro de autoría | N | M11 | planned |
| DFX-F-0581 | Revisión colaborativa | N | M11 | planned |
| DFX-F-0582 | Edición concurrente de nodos (CRDT) | N | M11 | planned |
| DFX-F-0583 | Presencia de usuarios | N | M11 | planned |
| DFX-F-0584 | Comentarios anclados a nodos | N | M11 | planned |
| DFX-F-0585 | Permisos por subgrafo | N | M11 | planned |
| DFX-F-0586 | Bloqueo opcional de recursos | N | M11 | planned |
| DFX-F-0587 | Sesiones remotas | N | M11 | planned |
| DFX-F-0588 | Servidores autohospedados | N | M11 | planned |
| DFX-F-0589 | Trabajo offline con sincronización posterior | N | M11 | planned |
| DFX-F-0590 | Monitor de rendimiento por nodo | H | M14 | planned |
| DFX-F-0591 | Inspección de atributos en hoja de cálculo | H | M14 | planned |
| DFX-F-0592 | Breakpoints en el grafo | N | M14 | planned |
| DFX-F-0593 | Ejecución paso a paso | N | M14 | planned |
| DFX-F-0594 | Procedencia de datos: qué nodos determinaron un elemento concreto | N | M14 | planned |
| DFX-F-0595 | Detección de NaN e infinitos | N | M14 | planned |
| DFX-F-0596 | Visualización del uso de memoria | N | M14 | planned |
| DFX-F-0597 | Comparación de resultados entre versiones | N | M14 | planned |
| DFX-F-0598 | Detección de fugas | N | M14 | planned |
| DFX-F-0599 | Pruebas unitarias de grafos y operadores | N | M14 | planned |
| DFX-F-0600 | Recomendaciones automáticas de optimización | N | M14 | planned |
| DFX-F-0601 | Pruebas de propiedades geométricas (manifold, orientación) | N | M14 | planned |
| DFX-F-0602 | Fuzz testing de archivos y grafos | N | M14 | planned |
| DFX-F-0603 | Validación automática de unidades físicas | N | M14 | planned |
| DFX-F-0604 | Análisis estático de procedimientos | N | M14 | planned |
| DFX-F-0605 | Presupuestos de memoria por nodo | N | M14 | planned |
| DFX-F-0606 | Permisos granulares para plugins | N | M14 | planned |
| DFX-F-0607 | Proveniencia de assets y contenido generado | N | M14 | planned |
| DFX-F-0608 | Detección de dependencias vulnerables | N | M14 | planned |
| DFX-F-0609 | Validación automática de proyectos (motor Sentinel) | N | M14 | planned |
| DFX-F-0610 | Generación automática de casos de prueba | N | M14 | planned |
| DFX-F-0611 | Pruebas de regresión y benchmarks con escenas y hardware de referencia | P | M14 | planned |
| DFX-F-0612 | Autoguardado y recuperación de sesiones | H, P | M14 | planned |
| DFX-F-0613 | Compilación de operadores a WebAssembly | N | M13 | planned |
| DFX-F-0614 | Cómputo y render con WebGPU | N | M13 | planned |
| DFX-F-0615 | Publicación de generadores como aplicaciones web | N | M13 | planned |
| DFX-F-0616 | Configuradores para clientes sin instalar el editor | N | M13 | planned |
| DFX-F-0617 | Ejecución en dispositivos móviles | N | M13 | planned |
| DFX-F-0618 | Generación de aplicaciones interactivas | N | M13 | planned |
| DFX-F-0619 | Conexión a bases de datos SQL | N | M12 | planned |
| DFX-F-0620 | Nodos HTTP y REST | N | M12 | planned |
| DFX-F-0621 | MQTT para sensores | N | M12 | planned |
| DFX-F-0622 | Streams de datos en tiempo real | N | M12 | planned |
| DFX-F-0623 | Integración con sistemas de robótica | N | M12 | planned |
| DFX-F-0624 | Importación de tablas CSV y JSON | H | M12 | planned |
| DFX-F-0625 | Audio y vídeo como datos del grafo | N | M12 | planned |
| DFX-F-0626 | Viewport 3D sobre Vulkan | H22 | M5 | planned |
| DFX-F-0627 | Navegación, selección y manipulación en viewport | H | M5 | planned |
| DFX-F-0628 | Visualizadores de atributos en viewport | H | M5 | planned |
| DFX-F-0629 | Editor de nodos: conexiones, búsqueda, organización | H | M5 | planned |
| DFX-F-0630 | Editor de parámetros generado desde el esquema del nodo | H | M5 | planned |
| DFX-F-0631 | Árbol y outliner de escena | H | M5 | planned |
| DFX-F-0632 | Timeline y reproducción | H | M5 | planned |
| DFX-F-0633 | Editor de curvas, keyframes y dopesheet | H | M5 | planned |
| DFX-F-0634 | Editor visual de materiales | H | M5 | planned |
| DFX-F-0635 | Vista de render interactiva | H | M5 | planned |
| DFX-F-0636 | Visor de imágenes, secuencias y flipbook | H | M5 | planned |
| DFX-F-0637 | Consola Python | H | M5 | planned |
| DFX-F-0638 | Navegador de assets | H | M5 | planned |
| DFX-F-0639 | Navegador de archivos con soporte de secuencias | H | M5 | planned |
| DFX-F-0640 | Shelf tools que generan redes automáticamente | H | M5 | planned |
| DFX-F-0641 | Workspaces personalizables | H | M5 | planned |
| DFX-F-0642 | Gizmos y manipuladores interactivos | H | M5 | planned |
| DFX-F-0643 | Ayuda contextual | H | M5 | planned |
| DFX-F-0644 | Monitor de tareas y simulaciones | H | M5 | planned |
| DFX-F-0645 | Snapping | H | M5 | planned |
| DFX-F-0646 | Atajos configurables | H | M5 | planned |
| DFX-F-0647 | Soporte de tabletas gráficas | H | M5 | planned |
| DFX-F-0648 | Múltiples monitores | H | M5 | planned |
| DFX-F-0649 | Temas visuales | H | M5 | planned |
| DFX-F-0650 | Interfaz rediseñada | H22 | M5 | planned |
| DFX-F-0651 | Generador de rampas de color dibujando en pantalla | H22 | M5 | planned |
| DFX-F-0652 | Menús radiales | H | M5 | planned |
| DFX-F-0653 | Gestión de color OpenColorIO en todos los visores | H | M5 | planned |
| DFX-F-0654 | Editor de nodos semántico con zoom por niveles | N | M5 | planned |
| DFX-F-0655 | Organización automática de grafos | N | M5 | planned |
| DFX-F-0656 | Modo principiante y modo experto | N | M5 | planned |
| DFX-F-0657 | Tutoriales interactivos dentro de proyectos | N | M5 | planned |
| DFX-F-0658 | Comandos por voz | N | M5 | planned |
| DFX-F-0659 | Interfaz adaptable al flujo de trabajo | N | M5 | planned |
| DFX-F-0660 | Edición inmersiva en VR y AR | N | M5 | planned |
| DFX-F-0661 | Interfaces personalizadas sin código | N | M5 | planned |
| DFX-F-0662 | Previsualización adaptativa | N | M5 | planned |
| DFX-F-0663 | Selección automática de resolución | N | M5 | planned |
| DFX-F-0664 | Accesibilidad: lector de pantalla, contraste, uso completo con teclado | F | M5 | planned |
| DFX-F-0665 | Localización a varios idiomas | F | M5 | planned |
| DFX-F-0666 | USD, USDA y USDC | H | M7 | planned |
| DFX-F-0667 | Alembic | H | M7 | planned |
| DFX-F-0668 | FBX | H | M7 | planned |
| DFX-F-0669 | OBJ | H | M7 | planned |
| DFX-F-0670 | glTF y GLB | H | M7 | planned |
| DFX-F-0671 | STL | H | M7 | planned |
| DFX-F-0672 | PLY | H | M7 | planned |
| DFX-F-0673 | OpenVDB | H | M7 | planned |
| DFX-F-0674 | OpenEXR | H | M7 | planned |
| DFX-F-0675 | PNG, JPEG y TIFF | H | M7 | planned |
| DFX-F-0676 | MaterialX | H | M7 | planned |
| DFX-F-0677 | BVH | H | M7 | planned |
| DFX-F-0678 | LAS y LAZ | P | M7 | planned |
| DFX-F-0679 | CSV y JSON | H | M7 | planned |
| DFX-F-0680 | WAV | H | M7 | planned |
| DFX-F-0681 | Formato binario nativo de geometría (equivalente a .bgeo) | H | M7 | planned |
| DFX-F-0682 | Formato propio de proyecto procedural | P | M7 | planned |
| DFX-F-0683 | Formato propio de caché comprimido con Zstandard | P | M7 | planned |
| DFX-F-0684 | Formatos de Gaussian splats | H22 | M7 | planned |
| DFX-F-0685 | Especificaciones abiertas de todos los formatos propios | P | M7 | planned |
| DFX-F-0686 | Capa de interoperabilidad universal (motor Bridge) | N | M7 | planned |
| DFX-F-0687 | Empaquetado espacial de objetos | H | M7 | planned |
| DFX-F-0688 | Herramientas de motion graphics | H | M7 | planned |
| DFX-F-0689 | Optimización de assets para juegos: impostores, atlas, flowmaps, vertex animation textures | H | M7 | planned |
| DFX-F-0690 | Integración con pipelines de producción | P | M7 | planned |
| DFX-F-0691 | Diagramas de Voronoi 2D y 3D generales | H | M7 | planned |
| DFX-F-0692 | Patrones y mosaicos procedurales (tiling) | H | M7 | planned |
| DFX-F-0693 | Windows | H | M14 | planned |
| DFX-F-0694 | Linux x86-64 | H | M14 | planned |
| DFX-F-0695 | macOS con Apple Silicon | H | M14 | planned |
| DFX-F-0696 | Linux ARM | H22 | M14 | planned |
| DFX-F-0697 | Biblioteca matemática de mayor estabilidad numérica | H22 | M14 | planned |
| DFX-F-0698 | Asignadores de memoria optimizados por plataforma | H22 | M14 | planned |
| DFX-F-0699 | Viewport a 60 FPS en escenas de referencia moderadas | P | M14 | planned |
| DFX-F-0700 | Respuesta de UI inferior a 16 ms en operaciones ligeras | P | M14 | planned |
| DFX-F-0701 | Procesamiento de millones de puntos | P | M14 | planned |
| DFX-F-0702 | Migración de proyectos entre versiones | P | M14 | planned |
| DFX-F-0703 | Reproducibilidad CPU/GPU definida por tolerancias | P | M14 | planned |
| DFX-F-0704 | Recuperación ante fallos | P | M14 | planned |
| DFX-F-0705 | Sin activación online ni servidores obligatorios | P | M14 | planned |
| DFX-F-0706 | Núcleo con licencia Apache 2.0 y auditoría de dependencias | P | M14 | planned |
| DFX-F-0707 | Documentación de cada operador | P | M14 | planned |
| DFX-F-0708 | Ejemplos reproducibles | P | M14 | planned |
| DFX-F-0709 | Gobernanza comunitaria | P | M14 | planned |
| DFX-F-0710 | Integración inicial como extensión de Blender | P | M14 | planned |
| DFX-F-0711 | Modelo de financiación sostenible | F | M14 | planned |
| DFX-F-0712 | Política de contribuciones (CLA o DCO) | F | M14 | planned |
| DFX-F-0713 | Telemetría opcional y anónima | F | M14 | planned |
| DFX-F-0714 | Persistent UUID and strong entity IDs | DFX | M1 | partial |
| DFX-F-0715 | Ten core Value alternatives and type registry | DFX | M1 | partial |
| DFX-F-0716 | Typed buffers and lifetime-safe views | DFX | M1 | verified-platform |
| DFX-F-0717 | Memory budgets and allocation telemetry | DFX | M1 | partial |
| DFX-F-0718 | Persistent topology correspondence and ambiguity diagnostics | DFX | M3 | planned |
| DFX-F-0719 | Regional evaluation contract and dependency halos | DFX | M2 | planned |
| DFX-F-0720 | Adaptive precision and numerical error estimates | DFX | M1 | planned |
| DFX-F-0721 | Graph provenance including external assets and model versions | DFX | M2 | planned |
| DFX-F-0722 | Artist-authored graph assertions and regression suites | DFX | M2 | planned |
| DFX-F-0723 | Atomic recovery and plugin fault isolation | DFX | M1 | planned |
| DFX-F-0724 | Agent build evidence and independent review gates | DFX | M0 | planned |
| DFX-F-0725 | Stable schema migration and unknown operator preservation | DFX | M1 | planned |
| DFX-F-0726 | Eight evaluation domain contracts | DFX | M2 | planned |
| DFX-F-0727 | Explicit deterministic execution tiers | DFX | M2 | planned |
| DFX-F-0728 | Migration analyzer and conversion report | DFX | M7 | planned |
| DFX-F-0729 | Accessibility keyboard and screen reader contracts | DFX | M5 | planned |
| DFX-F-0730 | Local-first AI approval and transactional rollback | DFX | M10 | planned |
| DFX-F-0731 | C ABI ownership and compatibility contract | DFX | M13 | planned |
| DFX-F-0732 | Canonical cache key and temporal dependency separation | DFX | M2 | planned |
| DFX-F-0733 | Clean-room provenance and dependency license audit | DFX | M0 | planned |
| DFX-F-0734 | Headless CLI bootstrap and diagnostics | DFX | M0 | verified-linux-debug |
| DFX-F-0735 | Windows ARM64 and mobile runtime feasibility | DFX | M13 | planned |
| DFX-F-0736 | Versioned project schema and atomic writes | DFX | M1 | partial |
| DFX-F-0737 | Stable built-in type IDs across sessions | DFX | M1 | planned |
| DFX-F-0738 | Resource cancellation and bounded execution | DFX | M2 | planned |

Build 0008 evidence: DFX-F-0001 remains partial; demand-driven functional execution verified on Linux, persistent incremental cache pending. See builds/0008/verification.md.
