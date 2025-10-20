#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#include "libreria.archivos.h"
#include "libreria.menus.h"
#include "libreria.estructuras.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"

#define ESC 27

int main()
{
    InicioDeSesion(ARCHIVO_CLIENTES, ARCHIVO_CUENTA_CLIENTES, ARCHIVO_CUENTA_USUARIOS);

    return 0;
}


