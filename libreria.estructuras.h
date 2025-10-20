#ifndef LIBRERIA_ESTRUCTURAS_H_INCLUDED
#define LIBRERIA_ESTRUCTURAS_H_INCLUDED




///Estructura: Patente


typedef struct {
char letras[3];
char numeros[3];
} stPatente;

///Estructura: Vehículo

typedef struct {
char marca[20];
char modelo[20];
int anio;
int kms;
float precioDeAlquilerDiario;
char tipoVehiculo[20]; /// 1-Auto, 2-Camioneta, 3-Utilitario
int disponibilidad; /// 1-disponible, 0-no disponible
stPatente patente;
} stVehiculo;


///Estructura: Persona


typedef struct {
int dni;
char nombre[50];
char telefono[20];
char direccion[100];
char rol[20]; /// Cliente del Sistema
} stCliente;


/// Estructura para tener las contraseñas y dnis de los usuarios para buscarlos a la hora de loguearse

typedef struct {
int dni;
char contrasenia[50];
} stAccederCuentaUsuario;


/// Estructura para tener las contraseñas y dnis de los clientes para buscarlos a la hora de loguearse

typedef struct {
int dni;
char contrasenia[50];
} stAccederCuentaCliente;


typedef struct {
int dni;
char nombre[50];
char telefono[20];
char direccion[100];
char rol[20]; /// Usuario del Sistema
} stUsuario;



///Estructura: Fecha

typedef struct {
int dia;
int mes;
int anio;
} stFecha;

///Estructura: Alquiler

typedef struct {
stFecha fechaInicio;
stFecha fechaFin;
stPatente vehiculo;
int dniCliente;
float precioTotal;
char estado[10];
} stAlquiler;





#endif // LIBRERIA_ESTRUCTURAS_H_INCLUDED
