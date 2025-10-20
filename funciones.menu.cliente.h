#ifndef FUNCIONES_MENU_CLIENTE_H_INCLUDED
#define FUNCIONES_MENU_CLIENTE_H_INCLUDED


#include "libreria.archivos.h"
#include "libreria.menus.h"
#include "libreria.estructuras.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"


 void InicioDeSesion(char archivoCliente[], char archivoContraseniaCliente[], char archivoContraseniaUsuario[]);

void muestraUnVehiculo(stVehiculo a);
void muestraArchivoTodosLosVehiculos1(char archivoVehiculos[]);
int retornaCantidadDeRegistrosArchivo(char archivo[]);
void pasaArchivoVehiculoToArregloParaSerOrdenadoYmostrado(char archivo[]);
int posicionMenorEstructuraVehiculoPorAnio(stVehiculo a[], int posicion, int validos);
void ordenacionPorSeleccionEstructuraVehiculoPorAnio(stVehiculo a[], int validos);
void muestraUnEstructuraVehiculo(stVehiculo a);
void mostrarEstructuraVehiculo(stVehiculo a[], int validos);
void pasaArchivoVehiculoToArregloParaSerOrdenadoYmostradoMenores5anios(char archivo[]);
void muestraArchivoTodosLosVehiculosDisponiblesHoy(char archivoVehiculos[]);
void verInformacionDeUnVehiculo(char archivoVehiculos[]);
 int existeOnoPatenteLetraYNumero(char archivo[], char letra[]);
 int conocerPosicionDeLaPatenteEnElArchivo(char archivo[], char letra[]);
void muestraVehiculoAEleccion(char archivo[], int pos);
void mostrarVehiculosPorOrdenDePrecio(char archivo[]);
int posicionMenorEstructuraVehiculoPorPrecio(stVehiculo a[], int posicion, int validos);
void ordenacionPorSeleccionEstructuraVehiculoPorPrecio(stVehiculo a[], int validos);
int retornaCantidadDeRegistrosArchivoVehiculosDisponibles(char archivo[]);
void invertirEstructuraVehiculo(stVehiculo a[], int validos);
void mostrarVehiculosPorOrdenDePrecioDisponibles(char archivo[]);
void modificarDatosClienteAeleccion(char archivo[], int pos);
stCliente modificarDatosCliente(stCliente a);
void muestraUnCliente(stCliente a);
stCliente cargaUnCliente();
void archivoCargarDatoPersona(char archivoPersona[]);
int buscarSiYaEsClienteOUsuario(char archivoContraseniaCliente[], char archivoContraseniaUsuario[], int dni, int *posicion);
void archivoCargarDatoCliente(char archivoPersona[], char archivoCuenta[]);
stAccederCuentaCliente crearCuentaCliente();
 int retornaPosicionDNIParaModificarCliente(char archivo[], int dni);
 int calcularDias(stFecha inicio, stFecha fin);
 stAlquiler hacerUnAlquiler(char vehiculos[], int dni);
 void agregarAlquiler(char archivoAlquileres[], int dni);
void muestraUnAlquiler (stAlquiler a);
void muestraArchivoUltimoAlquilerCliente(char archivo[], int dni);
void muestraBannerMenuCliente();
void seleccioneOpcion();
void mostraAlquileresDeUnDNI(char archivoAlquileres[], int dni);
int existeOnoPatenteLetraYNumeroAlquiler(char archivo[], char letra[]);
int conocerPosicionDeLaPatenteEnElArchivoAlquiler(char archivo[], char letra[]);
stAlquiler modificarDatosUnAlquiler(stAlquiler a, char archivo[], char letras[]);
void modificarDatosAlquilerAeleccion(char archivo[], int dni);
 int conocerPosicionDeLaPatenteEnElArchivoVehiculo(char archivo[], char letra[]);
  int retornaSiDNIEstaEnArchivoAlquiler(char archivo[], int dni);
void darDeBajaUnAlquiler(char archivoAlquiler[],char archivoVehiculo[], int dni);
 void muestraUnClienteConDNI(char archivoCliente[], int dni);
 void muestraArchivoTodosLosVehiculosNoDisponiblesHoy(char archivoVehiculos[]);
void muestraArchivoTodosLosVehiculosNoDisponiblesHoy(char archivoVehiculos[]);
void muestraArchivoAlquileresActivos(char archivo[]);
void muestraArchivoAlquileres(char archivo[]);



#endif // FUNCIONES_MENU_CLIENTE_H_INCLUDED
