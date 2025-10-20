#ifndef LIBRERIA_ARCHIVOS_H_INCLUDED
#define LIBRERIA_ARCHIVOS_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>


#include "libreria.archivos.h"
#include "libreria.menus.h"
#include "libreria.estructuras.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"


#define ARCHIVO_USUARIOS "usuarios.bin"
#define ARCHIVO_CLIENTES "clientes.bin"
#define ARCHIVO_VEHICULOS "patentes.bin"
#define ARCHIVO_ALQUILERES "alquileres.bin"
#define ARCHIVO_CUENTA_USUARIOS "cuentaUsuarios.bin"
#define ARCHIVO_CUENTA_CLIENTES "cuentaClientes.bin"

#define ARCHIVO_TEMPORAL_CLIENTES "temporalCliente.bin"
#define ARCHIVO_TEMPORAL_USUARIOS "temporalUsuario.bin"
#define ARCHIVO_CUENTAS_CLIEN_TEMPORAL "cuentasTempClientes.bin"
#define ARCHIVO_CUENTAS_USUA_TEMPORAL "cuentasTempUsuarios.bin"


void generarArchivoUsuarios(const char* nombreArchivo);
void generarArchivoClientes(const char* nombreArchivo);
void generarArchivoCuentaUsuario(const char* nombreArchivo);
void generarArchivoCuentaCliente(const char* nombreArchivo);


void mostrarArchivoClientes(const char* nombreArchivo);
void muestraTodasLasCuentasClientes(stAccederCuentaCliente a);

#endif // LIBRERIA_ARCHIVOS_H_INCLUDED
