Para compilar en Linux, ejecuta gcc -std=c11 -Wall -Wextra simulador.c -o simulador. Para iniciar, se ejecuta ./simulador.
Se ingresa el disco en MB, el bloque en KB, el mecanismo (contigua, enlazada o indexada) y el rango de tamaños de archivos en KB. Se suponen entradas válidas y tamaños positivos.
Cada dos segundos se crea un archivo aleatorio. Contigua usa bloques consecutivos, enlazada guarda enlaces e indexada reserva bloques índice. Las direcciones simuladas ocupan 4 bytes. Desde el segundo 30 se elimina y consulta un archivo cada cinco segundos. Se muestra la posición lógica, el bloque físico, los accesos y la fragmentación externa.
Termina cuando falta espacio o la fragmentación impide asignar un archivo contiguo. Muestra utilización del disco, archivos creados y eliminados, fragmentación y promedio de accesos.

*Funciones del programa*

main lee los parámetros y controla la simulación.
aleatorio sortea tamaños, archivos y posiciones.
mostrarFragmentacion calcula los bloques libres fuera del mayor tramo libre.
