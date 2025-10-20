#ifndef FUNCIONES_MENU_USUARIO_H_INCLUDED
#define FUNCIONES_MENU_USUARIO_H_INCLUDED

#include "libreria.archivos.h"
#include "libreria.estructuras.h"
#include "libreria.menus.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"


stVehiculo cargaUnVehiculo();
void agregarVehiculos(char archivoVehiculos[]);
void modificarDatosVehiculoAeleccion(char archivo[], int pos);
stVehiculo modificarDatosVehiculo(stVehiculo a);
void muestraArchivoClientes(char archivo[]);
int saberSiDNIesCliente(char archivoCliente[], int dni);
void muestraUnClienteSegunDNI(char archivoCliente[]);
void modificarDatosUsuarioAeleccion(char archivo[], int pos);
stUsuario modificarDatosUsuario(stUsuario a);
void muestraUnUsuario(stUsuario a);
void pasaArchivoVehiculoToArregloParaSerOrdenadoYmostradoMenores5aniosDisponibles(char archivo[]);
 stUsuario cargaUnUsuario();
 void archivoCargarDatoUsuario(char archivoPersona[], char archivoCuenta[]);
stAccederCuentaUsuario crearCuentaUsuario();
void muestraArchivoUsuarios(char archivoUsuario[]);
int retornaPosicionDNIParaModificarUsuario(char archivo[], int dni);
 int retornaPosicionParaModificarVehiculo(char archivoVehiculo[]);
 int retornaSiPatenteExiste(char archivoVehiculo[], char letras[3], char numeros[3]);
void mostrarTabla(stAlquiler alquileres);
void mostrarTablaAlquileres(char archivoAlquileres[]);
void mostrarDatosAlquilerPorFechaDeInicioYpatente(char archivoAlquileres[]);
void buscaYmuestraAlquilerPrecioTotalMasAlto(char archivoAlquileres[]);
int saberSiDniExisteEnAlquileres (char archivoAlquileres[], int dni);
void mostrarDatosAlquiler(stAlquiler alquiler);
void cargarFechaInicioYpatente(int *dia,int *mes,int *anio,char letrasPatente[],char numerosPatente[]);
void sumaAlquileresPorMesAnio(char archivoAlquileres[], int mes, int anio) ;
void muestraAlquileresSegunDni(char archivoAlquileres[]);
void muestraBannerMenuUsuario();
int existeOnoDniCliente(char archivoClientes[],int dni);
void eliminarClienteCreandoUnArchivoTemporal(char archivo[],int dni);
void eliminarCuentaCliente(char archivoCuentas[],int dni);
void borrarCliente();
int existeOnoDniUsuario(char archivo[],int dni);
void eliminarUsuarioCreandoUnArchivoTemporal(char archivo[], int dni);
void eliminarCuentaUsuario(char archivoCuentas[],int dni);
void mostraAlquileresSegunDni(char archivoAlquileres[]);
void borrarUsuario();
void muestraUnUsuarioConDNI(char archivoUsuario[], int dni);



#endif // FUNCIONES_MENU_USUARIO_H_INCLUDED
