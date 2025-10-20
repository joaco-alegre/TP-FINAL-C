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



void generarArchivoUsuarios(const char* nombreArchivo)
{
    stUsuario usuarios[] =
    {
        {44144822, "Joaquin Alegre", "2233034808", "Pescadores 2815", "Usuario"},
        {44144822, "Marcos Bettinelli", "2233034808", "Pescadores 2815", "Usuario"},
        {44144822, "Franco Bavaresco", "2233034808", "Pescadores 2815", "Usuario"},
        {44144822, "Joaquin Alegre", "2233034808", "Pescadores 2815", "Usuario"},

    };

    int validosUsuarios = sizeof(usuarios) / sizeof(stUsuario);

    FILE* archivo = fopen(nombreArchivo, "wb");
    if (!archivo)
    {
        perror("Error al abrir el archivo de usuarios ");
        return;
    }

    fwrite(usuarios, sizeof(stUsuario), validosUsuarios, archivo);
    fclose(archivo);

    printf("Archivo de usuario generado exitosamente.\n");

}

void generarArchivoClientes(const char* nombreArchivo)
{
    stCliente clientes[] =
    {
        {44332211, "Roman Perez", "2234216132", "Juan B. Justo 778", "Cliete"},
        {44332211, "Roman Perez", "2234216132", "Juan B. Justo 778", "Cliete"},
        {44332211, "Roman Perez", "2234216132", "Juan B. Justo 778", "Cliete"},
    };

    int validosClientes = sizeof(clientes) / sizeof(stCliente);

    FILE* archivo = fopen(nombreArchivo, "wb");
    if (!archivo)
    {
        perror("Error al abrir el archivo de clientes");
        return;
    }

    fwrite(&clientes, sizeof(stCliente), validosClientes, archivo);
    fclose(archivo);

    printf("Archivo de clientes generado exitosamente.\n");
}


void generarArchivoCuentaUsuario(const char* nombreArchivo)
{
    stAccederCuentaUsuario cuenta[] =
    {
        {44144822, "casa"}, /// Joaquin Alegre
        {44332211, "auto"}, /// Marcos Bettinelli
        {44332211, "perro"}, /// Franco Bavaresco
        {44332211, "arbol"}, ///

    };

    int validosCuentas = sizeof(cuenta) / sizeof(stAccederCuentaUsuario);

    FILE* archivo = fopen(nombreArchivo, "wb");
    if (!archivo)
    {
        perror("Error al abrir el archivo de cuentas");
        return;
    }

    fwrite(cuenta, sizeof(stAccederCuentaUsuario), validosCuentas, archivo);
    fclose(archivo);

    printf("Archivo de cuentas usuario generado exitosamente.\n");
}




void generarArchivoCuentaCliente(const char* nombreArchivo)
{
    stAccederCuentaCliente cuenta[] =
    {
        {44332211, "casa"},
        {44332211, "casa"},
        {44332211, "casa"},

    };

    int validosCuentas = sizeof(cuenta) / sizeof(stAccederCuentaCliente);

    FILE* archivo = fopen(nombreArchivo, "wb");
    if (!archivo)
    {
        perror("Error al abrir el archivo de cuentas");
        return;
    }

    fwrite(cuenta, sizeof(stAccederCuentaCliente), validosCuentas, archivo);
    fclose(archivo);

    printf("Archivo de cuentas cliente generado exitosamente.\n");
}


void mostrarArchivoClientes(const char* nombreArchivo)
{
    FILE* archivo = fopen(nombreArchivo, "rb");
    if (!archivo)
    {
        perror("Error al abrir el archivo de clientes ");
        return;
    }
    stCliente a;

    while (fread(&a, sizeof(stCliente), 1, archivo))
    {

        muestraUnCliente(a);
    }

    fclose(archivo);
}


void mostrarArchivoCuentaClientes(const char* nombreArchivo)
{
    FILE* archivo = fopen(nombreArchivo, "rb");
    if (!archivo)
    {
        perror("Error al abrir el archivo de cuentas clientes ");
        return;
    }
    stAccederCuentaCliente a;

    while (fread(&a, sizeof(stAccederCuentaCliente), 1, archivo))
    {

         muestraTodasLasCuentasClientes(a);
    }

    fclose(archivo);
}

    void muestraTodasLasCuentasClientes(stAccederCuentaCliente a){

    printf("\n DNI: %d", a.dni);
    printf("\n contrasenia: %s", a.contrasenia);
    printf("\n==================\n");
    }
