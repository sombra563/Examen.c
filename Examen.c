#include <stdio.h>

#define TOTAL_ASIENTOS 40
#define ASIENTOS_VENDIBLES 38

typedef struct {
    int vendido;
    int destino;
    int tipoTarifa;
    int pagadoCentavos;
} Boleto;

Boleto boletos[TOTAL_ASIENTOS + 1];
long long totalCobradoCentavos = 0;
long long totalDevueltoCentavos = 0;

int leerNumero(const char *mensaje, int minimo, int maximo) {
    int numero;
    int caracter;

    while (1) {
        printf("%s", mensaje);
        if (scanf("%d", &numero) != 1) {
            if (feof(stdin)) {
                return -1;
            }
            printf("Entrada inválida. Ingrese un número.\n");
            while ((caracter = getchar()) != '\n' && caracter != EOF) {
                /* Descarta la entrada inválida. */
            }
            continue;
        }
        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta caracteres sobrantes de la línea. */
        }
        if (numero < minimo || numero > maximo) {
            printf("Ingrese un número entre %d y %d.\n", minimo, maximo);
            continue;
        }
        return numero;
    }
}

int obtenerTarifaBase(int destino) {
    if (destino == 1) return 450;
    if (destino == 2) return 600;
    return 1200;
}

const char *obtenerNombreDestino(int destino) {
    if (destino == 1) return "Ambato";
    if (destino == 2) return "Riobamba";
    return "Cuenca";
}

const char *obtenerNombreTarifa(int tipo) {
    if (tipo == 1) return "Completo";
    if (tipo == 2) return "Estudiante (30% descuento)";
    return "Tercera edad (50% descuento)";
}

int obtenerDescuento(int base, int tipo) {
    if (tipo == 2) return (base * 30 + 50) / 100;
    if (tipo == 3) return (base * 50 + 50) / 100;
    return 0;
}

void mostrarDinero(long long centavos) {
    printf("$%lld.%02lld", centavos / 100, centavos % 100);
}

void venderBoleto(Boleto *lista) {
    int asiento, destino, tipo, base, descuento, total;
    Boleto *boleto;

    asiento = leerNumero("Asiento (3-40): ", 3, 40);
    if (asiento == -1) return;

    boleto = lista + asiento;
    if (boleto->vendido) {
        printf("Ese asiento ya está vendido.\n");
        return;
    }

    destino = leerNumero("Destino: 1) Ambato  2) Riobamba  3) Cuenca: ", 1, 3);
    if (destino == -1) return;
    tipo = leerNumero("Tarifa: 1) Completo  2) Estudiante  3) Tercera edad: ", 1, 3);
    if (tipo == -1) return;

    base = obtenerTarifaBase(destino);
    descuento = obtenerDescuento(base, tipo);
    total = base - descuento;

    printf("Tarifa base: "); mostrarDinero(base);
    printf("\nDescuento: "); mostrarDinero(descuento);
    printf("\nTotal a pagar: "); mostrarDinero(total);
    printf("\n");

    boleto->vendido = 1;
    boleto->destino = destino;
    boleto->tipoTarifa = tipo;
    boleto->pagadoCentavos = total;
    totalCobradoCentavos += total;
    printf("Boleto vendido correctamente.\n");
}

void mostrarAsientos(Boleto *lista) {
    int asiento;
    int libres = 0;
    Boleto *boleto;

    printf("\nAsientos: R=reservado, L=libre, V=vendido\n");
    for (asiento = 1; asiento <= TOTAL_ASIENTOS; asiento++) {
        boleto = lista + asiento;
        if (asiento <= 2) {
            printf("%2d:R  ", asiento);
        } else if (boleto->vendido) {
            printf("%2d:V  ", asiento);
        } else {
            printf("%2d:L  ", asiento);
            libres++;
        }
        if (asiento % 8 == 0) printf("\n");
    }
    printf("\nAsientos libres: %d de %d\n", libres, ASIENTOS_VENDIBLES);
}

void consultarBoleto(Boleto *lista) {
    int asiento = leerNumero("Número de asiento (1-40): ", 1, 40);
    Boleto *boleto;

    if (asiento == -1) return;
    if (asiento == 1 || asiento == 2) {
        printf("El asiento está reservado.\n");
        return;
    }

    boleto = lista + asiento;
    if (!boleto->vendido) {
        printf("El asiento está libre.\n");
        return;
    }

    printf("Destino: %s\n", obtenerNombreDestino(boleto->destino));
    printf("Tipo de tarifa: %s\n", obtenerNombreTarifa(boleto->tipoTarifa));
    printf("Valor pagado: "); mostrarDinero(boleto->pagadoCentavos);
    printf("\n");
}

void actualizarBoleto(Boleto *lista) {
    int asiento, destino, tipo, base, descuento, nuevoTotal, totalAnterior;
    Boleto *boleto;

    asiento = leerNumero("Asiento a actualizar (3-40): ", 3, 40);
    if (asiento == -1) return;
    boleto = lista + asiento;

    if (!boleto->vendido) {
        printf("No existe un boleto vendido en ese asiento.\n");
        return;
    }

    printf("Destino actual: %s; tarifa: %s\n",
           obtenerNombreDestino(boleto->destino),
           obtenerNombreTarifa(boleto->tipoTarifa));
    destino = leerNumero("Nuevo destino: 1) Ambato  2) Riobamba  3) Cuenca: ", 1, 3);
    if (destino == -1) return;
    tipo = leerNumero("Nueva tarifa: 1) Completo  2) Estudiante  3) Tercera edad: ", 1, 3);
    if (tipo == -1) return;

    base = obtenerTarifaBase(destino);
    descuento = obtenerDescuento(base, tipo);
    nuevoTotal = base - descuento;
    totalAnterior = boleto->pagadoCentavos;

    boleto->destino = destino;
    boleto->tipoTarifa = tipo;
    boleto->pagadoCentavos = nuevoTotal;
    totalCobradoCentavos += nuevoTotal - totalAnterior;

    printf("Boleto actualizado. Nuevo valor: ");
    mostrarDinero(nuevoTotal);
    printf("\n");
}

void devolverBoleto(Boleto *lista) {
    int asiento, retencion, devolucion;
    Boleto *boleto;

    asiento = leerNumero("Asiento a devolver (3-40): ", 3, 40);
    if (asiento == -1) return;
    boleto = lista + asiento;

    if (!boleto->vendido) {
        printf("No existe un boleto vendido en ese asiento.\n");
        return;
    }

    retencion = (boleto->pagadoCentavos + 5) / 10;
    devolucion = boleto->pagadoCentavos - retencion;
    printf("Retención del 10%%: "); mostrarDinero(retencion);
    printf("\nValor a devolver: "); mostrarDinero(devolucion);
    printf("\n");

    totalDevueltoCentavos += devolucion;
    boleto->vendido = 0;
    boleto->destino = 0;
    boleto->tipoTarifa = 0;
    boleto->pagadoCentavos = 0;
    printf("Boleto devuelto; el asiento está libre.\n");
}

void cerrarSalida(Boleto *lista) {
    int asiento;
    int vendidos = 0;
    int destinos[4] = {0, 0, 0, 0};
    int libres;
    double ocupacion;
    Boleto *boleto;

    for (asiento = 3; asiento <= TOTAL_ASIENTOS; asiento++) {
        boleto = lista + asiento;
        if (boleto->vendido) {
            vendidos++;
            destinos[boleto->destino]++;
        }
    }

    libres = ASIENTOS_VENDIBLES - vendidos;
    ocupacion = (double)vendidos * 100.0 / ASIENTOS_VENDIBLES;

    printf("\n=== CIERRE DE LA SALIDA DE LAS 08:00 ===\n");
    printf("Total cobrado por boletos: ");
    mostrarDinero(totalCobradoCentavos);
    printf("\nTotal devuelto a pasajeros: ");
    mostrarDinero(totalDevueltoCentavos);
    printf("\nSaldo final en caja: ");
    mostrarDinero(totalCobradoCentavos - totalDevueltoCentavos);
    printf("\nBoletos que quedan vendidos: %d\n", vendidos);
    printf("Pasajeros con destino a Ambato: %d\n", destinos[1]);
    printf("Pasajeros con destino a Riobamba: %d\n", destinos[2]);
    printf("Pasajeros con destino a Cuenca: %d\n", destinos[3]);
    printf("Asientos vendibles libres: %d de %d\n", libres, ASIENTOS_VENDIBLES);
    printf("Porcentaje de ocupación: %.2f%% (sobre los %d asientos vendibles)\n",
           ocupacion, ASIENTOS_VENDIBLES);
}

int main(void) {
    int opcion;
    int asiento;

    for (asiento = 0; asiento <= TOTAL_ASIENTOS; asiento++) {
        boletos[asiento].vendido = 0;
        boletos[asiento].destino = 0;
        boletos[asiento].tipoTarifa = 0;
        boletos[asiento].pagadoCentavos = 0;
    }

    do {
        printf("\n=== RUTA DEL SOL - SALIDA 08:00 ===\n");
        printf("1. Crear / vender boleto\n");
        printf("2. Leer disponibilidad\n");
        printf("3. Consultar boleto\n");
        printf("4. Actualizar boleto\n");
        printf("5. Eliminar / devolver boleto\n");
        printf("6. Cierre de salida\n");
        printf("0. Salir\n");
        opcion = leerNumero("Seleccione una opción: ", 0, 6);

        if (opcion == 1) venderBoleto(boletos);
        else if (opcion == 2) mostrarAsientos(boletos);
        else if (opcion == 3) consultarBoleto(boletos);
        else if (opcion == 4) actualizarBoleto(boletos);
        else if (opcion == 5) devolverBoleto(boletos);
        else if (opcion == 6) cerrarSalida(boletos);
        else if (opcion == 0) printf("Programa finalizado.\n");
    } while (opcion != 0);

    return 0;
}
