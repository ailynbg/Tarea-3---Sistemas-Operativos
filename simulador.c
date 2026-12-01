#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    int id;
    int tamanoKB;
    long long bloquesDatos;
    long long bloquesIndice;
    long long *bloques;

} Archivo;

//random
long long aleatorio(long long limite)
{
    long long numero = (long long)rand() * (RAND_MAX + 1LL) + rand();
    return numero % limite;
}

//fragmentacion
void mostrarFragmentacion(char *disco, long long totalBloques)
{
    long long libres = 0;
    long long tramo = 0;
    long long mayorTramo = 0;

    for (long long i = 0; i < totalBloques; i++) {
        if (disco[i] == 0) {
            libres++;
            tramo++;
            if (tramo > mayorTramo) {
                mayorTramo = tramo;
            }
        } else {
            tramo = 0;
        }
    }
    long long fragmentacion = libres - mayorTramo;
    printf("Fragmentacion externa: %lld bloques\n", fragmentacion);
}

int main(void)
{
    int discoMB, bloqueKB;
    char mecanismo[20];
    int minimoKB, maximoKB;

    printf("Tamaño del disco en MB: ");
    scanf("%d", &discoMB);
    printf("Tamaño de cada bloque en KB: ");
    scanf("%d", &bloqueKB);
    printf("Elige un mecanismo (contigua, enlazada o indexada): ");
    scanf("%19s", mecanismo);

    printf("Tamaño mínimo de archivo en KB(rango): ");
    scanf("%d", &minimoKB);
    printf("Tamaño máximo de archivo en KB(rango): ");
    scanf("%d", &maximoKB);

    long long discoKB = (long long)discoMB * 1024;
    long long totalBloques = discoKB / bloqueKB;
    long long bytesBloque = (long long)bloqueKB * 1024;

    //0 libre 1 ocupado
    char *disco = calloc(totalBloques, sizeof(char));
    long long *siguiente = malloc(totalBloques * sizeof(long long));
    Archivo *archivos = calloc(totalBloques, sizeof(Archivo));

    for (long long i = 0; i < totalBloques; i++) {
        siguiente[i] = -1;
    }
    int cantidadArchivos = 0;
    int proximoId = 1;
    int segundos = 0;
    long long consultas = 0;
    long long totalAccesos = 0;
    srand(time(NULL));

    while (1) {
        sleep(1);
        segundos++;

        // seg 30 y luego seg 5
        if (segundos >= 30 && segundos % 5 == 0) {
            if (cantidadArchivos > 0) {
                int elegido = aleatorio(cantidadArchivos);
                long long ocupados =archivos[elegido].bloquesDatos +archivos[elegido].bloquesIndice;
                for (long long i = 0; i < ocupados; i++) {
                    long long bloque = archivos[elegido].bloques[i];
                    disco[bloque] = 0;
                    siguiente[bloque] = -1;
                }

                printf("Segundo %d: archivo %d eliminado.\n",
                       segundos, archivos[elegido].id);
                free(archivos[elegido].bloques);
                for (int i = elegido; i < cantidadArchivos - 1; i++) {
                    archivos[i] = archivos[i + 1];
                }
                cantidadArchivos--;
                mostrarFragmentacion(disco, totalBloques);
            }
            if (cantidadArchivos > 0) {
                int elegido = aleatorio(cantidadArchivos);

                long long bytesArchivo = (long long)archivos[elegido].tamanoKB * 1024;
                long long posicion = aleatorio(bytesArchivo);
                long long capacidadDatos = bytesBloque;

                if (strcmp(mecanismo, "enlazada") == 0) {
                    capacidadDatos -= 4;
                }
                long long bloqueLogico = posicion / capacidadDatos;
                long long bloqueFisico = -1;
                long long accesos = 0;

                if (strcmp(mecanismo, "contigua") == 0) { //va seguido
                    bloqueFisico = archivos[elegido].bloques[0] + bloqueLogico;
                    accesos = 1;
                }

                if (strcmp(mecanismo, "enlazada") == 0) {//punteros
                    bloqueFisico = archivos[elegido].bloques[0];
                    accesos = 1;
                    for (long long i = 0; i < bloqueLogico; i++) {
                        bloqueFisico = siguiente[bloqueFisico];
                        accesos++;
                    }
                }

                if (strcmp(mecanismo, "indexada") == 0) {//indices
                    long long entradas = bytesBloque / 4;
                    long long numeroIndice = 0;
                    long long entrada = bloqueLogico;
                    long long indiceFisico = archivos[elegido].bloques[0];
                    while (numeroIndice < archivos[elegido].bloquesIndice- 1 &&entrada >= entradas- 1) {
                        entrada -= entradas - 1;
                        indiceFisico = siguiente[indiceFisico];
                        numeroIndice++;
                    }
                    bloqueFisico =archivos[elegido].bloques[archivos[elegido].bloquesIndice +bloqueLogico];
                    accesos = numeroIndice + 2;

                }

                printf("Archivo %d: byte logico %lld, bloque fisico %lld, accesos %lld\n",
                archivos[elegido].id, posicion, bloqueFisico, accesos);
                consultas++;
                totalAccesos += accesos;
            }
        }
        if (segundos % 2 != 0) {
            continue;
        }
        int tamanoKB =minimoKB + aleatorio((long long)maximoKB - minimoKB + 1);
        long long bytesArchivo = (long long)tamanoKB * 1024;
        long long capacidadDatos = bytesBloque;
        if (strcmp(mecanismo, "enlazada") == 0) {
            capacidadDatos -= 4;
        }
        long long bloquesDatos =(bytesArchivo + capacidadDatos - 1) / capacidadDatos;
        long long bloquesIndice = 0;
        if (strcmp(mecanismo, "indexada") == 0) {
            long long entradas = bytesBloque / 4;
            long long capacidadIndice = entradas;
            bloquesIndice = 1;
            while (capacidadIndice < bloquesDatos) {
                bloquesIndice++;
                capacidadIndice += entradas - 1;
            }
        }
        long long necesarios = bloquesDatos + bloquesIndice;
        long long libres = 0;
        for (long long i = 0; i < totalBloques; i++) {
            if (disco[i] == 0) {
                libres++;
            }
        }
        if (necesarios > libres) {
            printf("\nSegundo %d: espacio insuficiente para %d KB.\n",segundos, tamanoKB);
            break;
        }
        long long *elegidos = malloc(necesarios * sizeof(long long));

        long long encontrados = 0;

        for (long long i = 0;i < totalBloques && encontrados < necesarios;i++) {
            if (disco[i] == 0) {
                elegidos[encontrados] = i;
                encontrados++;
            } else if (strcmp(mecanismo, "contigua") == 0) {
                encontrados = 0;
            }
        }

        if (encontrados < necesarios) {
            printf("\nSegundo %d: la fragmentacion impide crear %d KB.\n",segundos, tamanoKB);
            free(elegidos);
            break;
        }

        for (long long i = 0; i < necesarios; i++) {
            disco[elegidos[i]] = 1;
            siguiente[elegidos[i]] = -1;
        }

        if (strcmp(mecanismo, "enlazada") == 0) {
            for (long long i = 0; i < necesarios - 1; i++) {
                siguiente[elegidos[i]] = elegidos[i + 1];
            }
        }

        if (strcmp(mecanismo, "indexada") == 0) {
            for (long long i = 0; i < bloquesIndice - 1; i++) {
                siguiente[elegidos[i]] = elegidos[i + 1];
            }
        }
        archivos[cantidadArchivos].id = proximoId;
        archivos[cantidadArchivos].tamanoKB = tamanoKB;
        archivos[cantidadArchivos].bloquesDatos = bloquesDatos;
        archivos[cantidadArchivos].bloquesIndice = bloquesIndice;
        archivos[cantidadArchivos].bloques = elegidos;
        cantidadArchivos++;
        proximoId++;
        mostrarFragmentacion(disco, totalBloques);
    }
    long long ocupados = 0;
    for (long long i = 0; i < totalBloques; i++) {
        ocupados += disco[i];
    }

    double promedio = 0;
    if (consultas > 0) {
        promedio = (double)totalAccesos / consultas;
    }

    printf("\nEstadisticas finales\n");
    printf("Disco utilizado: %lld de %lld KB (%.2f%%)\n",
           ocupados * bloqueKB, discoKB, 100.0 * ocupados * bloqueKB / discoKB);
    printf("Archivos creados: %d\n", proximoId - 1);
    printf("Archivos eliminados: %d\n", proximoId - 1 - cantidadArchivos);
    mostrarFragmentacion(disco, totalBloques);
    printf("Promedio de accesos: %.2f\n", promedio);

    for (int i = 0; i < cantidadArchivos; i++) {
      free(archivos[i].bloques);
    }
    free(archivos);
    free(siguiente);
    free(disco);

    return 0;
}
