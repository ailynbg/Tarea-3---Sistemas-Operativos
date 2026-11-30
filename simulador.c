#include <stdlib.h>
#include <string.h>
#include <time.h>    
#include <unistd.h> 
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int id;
    int tamanoKB;
    long long bloquesDatos;
    long long bloquesIndice;
    long long *bloques;
} Archivo;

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

    if (strcmp(mecanismo, "contigua") != 0 &&
        strcmp(mecanismo, "enlazada") != 0 &&
        strcmp(mecanismo, "indexada") != 0) {
        printf("Escribe contigua, enlazada o indexada en minúsculas.\n");
        return 1;
    }

    printf("Tamaño mínimo de archivo en KB(rango): ");
    scanf("%d", &minimoKB);

    printf("Tamaño máximo de archivo en KB(rango): ");
    scanf("%d", &maximoKB);

    long long discoKB = (long long)discoMB * 1024;
    long long totalBloques = discoKB / bloqueKB;
    long long bytesBloque = (long long)bloqueKB * 1024;

    if (totalBloques == 0) {
        printf("El disco es demasiado pequeño para contener un bloque.\n");
        return 1;
    }

    // 0 libre y 1 ocupado.
    char *disco = calloc(totalBloques, sizeof(char));

    Archivo *archivos = calloc(totalBloques, sizeof(Archivo));

    int cantidadArchivos = 0;
    int segundos = 0;
    srand(time(NULL));

    printf("\nDisco preparado con %lld bloques de %d KB.\n",totalBloques, bloqueKB);
    printf("Rango de archivos: %d a %d KB.\n", minimoKB, maximoKB);

    while (true) {
        sleep(2);
        segundos += 2;

        int tamanoKB = minimoKB + rand() % (maximoKB - minimoKB + 1);//tamaño aleatorio
        long long bytesArchivo = (long long)tamanoKB * 1024;
        long long capacidadDatos = bytesBloque;

        if (strcmp(mecanismo, "enlazada") == 0) {
            capacidadDatos -= 4;//puntero
        }
        long long bloquesDatos = (bytesArchivo + capacidadDatos - 1) / capacidadDatos;
        long long bloquesIndice = 0;

        if (strcmp(mecanismo, "indexada") == 0) {//indices
            long long entradas = bytesBloque / 4;
            bloquesIndice = 1;
            long long capacidadIndice = entradas;
            while (capacidadIndice < bloquesDatos) {
                bloquesIndice++;
                capacidadIndice += entradas - 1;
            }
        }
        long long necesarios = bloquesDatos + bloquesIndice;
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
            printf("\nNo se pudo asignar el archivo de %d KB.\n",tamanoKB);
            free(elegidos);
            break;
        }
        for (long long i = 0; i < necesarios; i++) {
            disco[elegidos[i]] = 1;
        }
        archivos[cantidadArchivos].id = cantidadArchivos + 1;
        archivos[cantidadArchivos].tamanoKB = tamanoKB;
        archivos[cantidadArchivos].bloquesDatos = bloquesDatos;
        archivos[cantidadArchivos].bloquesIndice = bloquesIndice;
        archivos[cantidadArchivos].bloques = elegidos;

        printf("\nSegundo %d: archivo %d creado, tamaño %d KB.\n",segundos, archivos[cantidadArchivos].id, tamanoKB);

        if (strcmp(mecanismo, "contigua") == 0) {
            printf("Bloques contiguos: ");
            for (long long i = 0; i < necesarios; i++) {
                printf("%lld ", elegidos[i]);
            }
            printf("\n");
        }
        if (strcmp(mecanismo, "enlazada") == 0) {
            printf("Cadena de bloques: ");

            for (long long i = 0; i < necesarios; i++) {
                printf("%lld -> ", elegidos[i]);
            }

            printf("FIN\n");
        }

        if (strcmp(mecanismo, "indexada") == 0) {
            printf("Bloques indice: ");

            for (long long i = 0; i < bloquesIndice; i++) {
                printf("%lld ", elegidos[i]);
            }

            printf("\nBloques de datos: ");

            for (long long i = bloquesIndice; i < necesarios; i++) {
                printf("%lld ", elegidos[i]);
            }

            printf("\n");
        }

        cantidadArchivos++;
    }
    for (int i = 0; i < cantidadArchivos; i++) {
        free(archivos[i].bloques);
    }
    free(archivos);
    free(disco);

    return 0;
}
