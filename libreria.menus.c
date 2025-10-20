#include "libreria.archivos.h"
#include "libreria.menus.h"
#include "libreria.estructuras.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"
#include <conio.h>

#define ESC 27


/// ========= MENU PRINCIPAL CLIENTE =====================


void  menuPrincipalCliente(int dni)
{
    int w, omc, oa, posicion,cv;
    char op;

    system("cls");
    muestraBannerMenuCliente();
    printf("\n\n\n\n");

    do
    {
        system("cls");
        muestraBannerMenuCliente();
        printf("\n\n");
        printf("                                          [1]:  VEHICULOS\n");
        printf("                                          [2]:  ALQUILER\n");
        printf("                                          [3]:  CUENTA PERSONAL\n");
        printf("\n                              --------------------------------------- \n");

        printf("                                  Seleccione la opcion para ingresar:  ");
        fflush(stdin);
        scanf("%d",&w);

        switch (w)
        {

        case 1:///Acciones que puede hacer el cliente respecto a los vehículos
            system("cls");

            muestraBannerMenuCliente();

            printf("                                        VEHICULOS\n");
            printf("\n                                 [1]: Ver listado de vehiculos. \n");
            printf("\n                                 [2]: Ver listado de vehiculos por orden de precio. \n");
            printf("\n                                 [3]: Ver listado de vehiculos por orden de antiguedad. \n");
            printf("\n                                 [4]: Ver listado de vehiculos menores a 5 anios de antiguedad. \n");
            printf("\n                                 [5]: Ver vehiculos disponibles el dia de hoy. \n");
            printf("\n                                 [6]: Ver vehiculos disponibles el dia de hoy ordenados por precio. \n");
            printf("\n                                 [7]: Ver informacion de un vehiculo en particular. \n");
            printf("\n                                 [8]: Volver al MENU ANTERIOR\n");
            printf("\n                              --------------------------------------- \n");

            printf("                                  Seleccione la opcion para ingresar:  ");

            scanf("%d",&cv);
            switch(cv)
            {
            case 1: /// 1 Ver listado de vehículos.

                system("cls");

                muestraArchivoTodosLosVehiculos1(ARCHIVO_VEHICULOS);

                break;

            case 2: /// 1 Ver listado de vehiculos por orden de precio.

                system("cls");

                mostrarVehiculosPorOrdenDePrecio(ARCHIVO_VEHICULOS);

                break;

            case 3: /// 3 Ver listado de vehiculos por orden de antiguedad.

                system("cls");

                pasaArchivoVehiculoToArregloParaSerOrdenadoYmostrado(ARCHIVO_VEHICULOS);

                break;

            case 4: /// 4 Ver listado de vehiculos menores a 5 anios de antiguedad.

                system("cls");


                pasaArchivoVehiculoToArregloParaSerOrdenadoYmostradoMenores5anios(ARCHIVO_VEHICULOS);

                break;

            case 5: /// 5 Ver vehiculos disponibles el dia de hoy.

                system("cls");

                 muestraArchivoTodosLosVehiculosDisponiblesHoy(ARCHIVO_VEHICULOS);

                break;

            case 6: /// 6  Ver vehiculos disponibles el dia de hoy ordenados por precio.

                system("cls");

                mostrarVehiculosPorOrdenDePrecioDisponibles(ARCHIVO_VEHICULOS);

                break;

            case 7: /// 7 Ver informacion de un vehiculo en particular.

                system("cls");

                verInformacionDeUnVehiculo(ARCHIVO_VEHICULOS);

                break;

            case 8: /// 8

                break;

            default:

                printf("La opcion seleccionada es incorrecta\n");

                 break;
            }
            break;

        ///

        case 2: ///ALQUILER
            system("cls");

            muestraBannerMenuCliente();
            printf("\n");

            printf("\n");
            printf("                                 ALQUILERES\n");
            printf("                            [1]: Alquilar un vehiculo.\n");
            printf("                            [2]: Mostrar datos de su/s alquiler/es activos. \n");
            printf("                            [3]: Mostrar datos de su historial de alquileres. \n");
            printf("                            [4]: Modificar su alquiler. \n");
            printf("                            [5]: Dar de baja un alquiler. \n");
            printf("                            [6]: Volver al MENU ANTERIOR\n");
            printf("\n                              --------------------------------------- \n");
            printf("\n");
            printf("                                  Seleccione la opcion para ingresar:  ");


            scanf("%d", &omc);
            switch(omc)
            {

            case 1: /// 1 Alquilar un vehiculo

            system("cls");

            printf("=========Autos disponibles para alquiler=========\n\n\n");

            muestraArchivoTodosLosVehiculosDisponiblesHoy(ARCHIVO_VEHICULOS);

            system("pause");

            agregarAlquiler(ARCHIVO_ALQUILERES, dni);

                break;

            case 2: /// 2 Mostrar datos de su/s alquiler/es activos.

            system("cls");

            muestraArchivoUltimoAlquilerCliente(ARCHIVO_ALQUILERES, dni);

                break;

            case 3: /// 3 Mostrar datos de su historial de alquileres.

                 system("cls");

                mostraAlquileresDeUnDNI(ARCHIVO_ALQUILERES, dni);

                break;

            case 4: /// 4 Modificar su alquiler.

                 system("cls");

                 modificarDatosAlquilerAeleccion(ARCHIVO_ALQUILERES, dni);

                break;

            case 5: /// 5 Dar de baja un alquiler.

                system("cls");

                darDeBajaUnAlquiler(ARCHIVO_ALQUILERES, ARCHIVO_VEHICULOS, dni);

                /// alquileres activos


                break;

            case 6: /// 6


                break;

            default:

                printf("La opcion seleccionada es incorrecta\n");

                break;
            }
            break;

        ///

        case 3:
            system("cls");
            muestraBannerMenuCliente();

            printf("                                          CUENTA PERSONAL\n");
            printf("                                     [1]: Ver sus datos personales. \n");
            printf("                                     [2]: Modificar alguno de sus datos personales. \n");
            printf("                                     [3]: Volver al MENU ANTERIOR\n");
            printf("\n                              ---------------------------------------------------------\n");
            printf("\n                                     Seleccione una opcion:  ");


            scanf("%d", &oa);
            switch(oa)
            {

            case 1:/// 1 Ver sus datos personales

                system("cls");

                muestraBannerMenuCliente();

                muestraUnClienteConDNI(ARCHIVO_CLIENTES, dni);

                break;


            case 2:/// 2 Modificar alguno de sus datos personales.

             system("cls");

            posicion = retornaPosicionDNIParaModificarCliente(ARCHIVO_CLIENTES, dni);

            modificarDatosClienteAeleccion(ARCHIVO_CLIENTES, posicion);

                break;

            case 3: /// 3

                break;

            default:

                system("cls");

                printf("La opcion seleccionada es incorrecta\n");

                break;
            }

            break;
        }

        printf("\n                                   Desea volver al menu anterior?\n\n");
        printf("                                   ESC para terminar el programa\n\n");
        printf("                                   Cualquier tecla para continuar\n");
        op=getch();
    }
    while(ESC != op);
}






/// ========= MENU PRINCIPAL USUARIO =====================








void  menuPrincipalUsuario(int dni)
{
    int opc,c,c1,c2,c4,c5,posicion,posicion3,posicion7, mes, anio;
     int posicion2;

    system("cls");
    muestraBannerMenuUsuario();
    printf("\n\n\n\n");

    do
    {

        system("cls");

        seleccioneOpcion();
        printf("\n");


        system("cls");
        muestraBannerMenuUsuario();
        printf("\n\n");
        printf("                                          [1]:  VEHICULOS\n");
        printf("                                          [2]:  CLIENTES\n");
        printf("                                          [3]:  ALQUILERES\n");
        printf("                                          [4]:  USUARIOS\n");
        printf("                                          [5]:  CUENTA PERSONAL\n\n");
        printf("\n                              --------------------------------------- \n");

        printf("                                  Seleccione la opcion para ingresar: ");
        fflush(stdin);
        scanf("%d",&c);

        switch (c)
        {

        case 1:/// VEHICULOS

            system("cls");
            muestraBannerMenuUsuario();
            printf("\n");

            printf("                                      VEHICULOS\n");

            printf("                                 [1]: Ver listado de vehiculos. \n");
            printf("                                 [2]: Agregar un vehiculo. \n");
            printf("                                 [3]: Modificar un vehiculo. \n");
            printf("                                 [4]: Ver informacion de un vehiculo. \n");
            printf("                                 [5]: Ver vehiculos disponibles. \n");
            printf("                                 [6]: Ver vehiculos no disponibles. \n");
            printf("                                 [7]: Volver al MENU ANTERIOR\n");
            printf("\n                              ---------------------------------------\n");
            printf("\n                                    Seleccione una opcion: ");

            fflush(stdin);
            scanf("%d", &c1);


            switch(c1)
            {
            case 1: /// 1 Ver listado de vehiculos.

                system("cls");

                printf("\n=====================================LISTA DE TODOS LOS VEHICULOS=====================================\n\n");

                muestraArchivoTodosLosVehiculos1(ARCHIVO_VEHICULOS);

                break;

            case 2: /// 2 Agregar un vehiculo.

                system("cls");

            agregarVehiculos(ARCHIVO_VEHICULOS);

                break;

            case 3: /// 3 Modificar un vehiculo.

            system("cls");

           muestraArchivoTodosLosVehiculos1(ARCHIVO_VEHICULOS);

           system("pause");

            posicion=retornaPosicionParaModificarVehiculo(ARCHIVO_VEHICULOS);

            modificarDatosVehiculoAeleccion(ARCHIVO_VEHICULOS, posicion);


                break;

            case 4: /// 4 ver informacion de un vehiculo

                system("cls");

                verInformacionDeUnVehiculo(ARCHIVO_VEHICULOS);

                break;

            case 5: /// 5 Ver vehiculos disponibles.

                system("cls");

                muestraArchivoTodosLosVehiculosDisponiblesHoy(ARCHIVO_VEHICULOS);

                break;

            case 6:

                system("cls");

                muestraArchivoTodosLosVehiculosNoDisponiblesHoy(ARCHIVO_VEHICULOS);

                break;

            case 7:

                break;

            default:

            printf("La opcion seleccionada es incorrecta\n");

                break;
            }

            break;

        case 2: /// 2 CLIENTES

            system("cls");
            muestraBannerMenuUsuario();
            printf("\n");

            printf("                                      CLIENTES\n");

            printf("                                 [1]: Ver lista de clientes registrados. \n");
            printf("                                 [2]: Ver datos de una persona. \n");
            printf("                                 [3]: Dar de Baja un Cliente\n");
            printf("                                 [4]: Volver al MENU ANTERIOR\n");
            printf("\n                              ---------------------------------------\n \n");
            printf("\n                                    Seleccione una opcion: ");

            fflush(stdin);
            scanf("%d", &c1);


            switch(c1)
            {
            case 1:///1 Ver lista de clientes registrados.

                system("cls");

                 printf("\n=============================LISTA DE TODOS LOS CLIENTES REGISTRADOS============================\n\n");

           muestraArchivoClientes(ARCHIVO_CLIENTES);

                break;

            case 2: ///2 Ver datos de una persona.

                system("cls");

                muestraUnClienteSegunDNI(ARCHIVO_CLIENTES);

                break;

            case 3: /// 3 Dar de Baja un Cliente

                system("cls");

                borrarCliente();

                break;


            case 4: /// 4

                break;

             default:

                printf("La opcion seleccionada es incorrecta\n");

                break;

            }

            break;

        case 3: /// ALQUILERES

            system("cls");
            muestraBannerMenuUsuario();
            printf("\n");

              printf("                                    ALQUILERES\n");
            printf("                                 [1]: Mostrar una tabla con fecha de inicio y patente de todos los alquileres.\n");
            printf("                                 [2]: Mostrar todos los datos de un alquiler dado su fecha de inicio y patente. \n");
            printf("                                 [3]: Sumar los importes de todos los alquileres en el mes y anio especificados. \n");
            printf("                                 [4]: Buscar y mostrar el alquiler con el precio total mas alto. \n");
            printf("                                 [5]: Mostrar una tabla con todos los alquileres realizados por un cliente dado su DNI. \n");
            printf("                                 [6]: Todos los alquileres activos. \n");
            printf("                                 [7]: Todo el historial de alquileres. \n");
            printf("                                 [8]: Volver al MENU ANTERIOR. \n");
            printf("\n                              ---------------------------------------\n \n");

            printf("\n                                    Seleccione una opcion: ");

            fflush(stdin);
            scanf("%d", &c1);


            switch(c1)
            {
            case 1: /// 1 Mostrar una tabla con fecha de inicio y patente de todos los alquileres.

                system("cls");

                printf("\n==========================LISTA CON INICIO Y PATENTE DE TODOS LOS ALQUILERES===========================\n\n");

                mostrarTablaAlquileres(ARCHIVO_ALQUILERES);

                break;

            case 2: ///2 Mostrar todos los datos de un alquiler dado su fecha de inicio y patente.

                system("cls");

         mostrarDatosAlquilerPorFechaDeInicioYpatente(ARCHIVO_ALQUILERES);

                break;

            case 3: /// 3 Sumar los importes de todos los alquileres en el mes y anio especificados.

            system("cls");
         printf("\nIngrese mes (en numero): ");
         scanf("%d", &mes);
         printf("\nIngrese anio (en numero): ");
         scanf("%d", &anio);

         sumaAlquileresPorMesAnio(ARCHIVO_ALQUILERES,mes,anio);

            break;

            case 4: /// 4 Buscar y mostrar el alquiler con el precio total mas alto.

                system("cls");

         buscaYmuestraAlquilerPrecioTotalMasAlto(ARCHIVO_ALQUILERES);

                break;

            case 5: /// 5 Mostrar una tabla con todos los alquileres realizados por un cliente dado su DNI.

                system("cls");

        mostraAlquileresSegunDni(ARCHIVO_ALQUILERES);

                break;

            case 6: /// 6 Todos los alquileres activos.

                system("cls");

                 muestraArchivoAlquileresActivos(ARCHIVO_ALQUILERES);

                break;

            case 7: /// 7 Todo el historial de alquileres.

                system("cls");

                 muestraArchivoAlquileres(ARCHIVO_ALQUILERES);

                 break;

            case 8: /// 8


                break;

             default:

                printf("La opcion seleccionada es incorrecta\n");

                break;

            }

            break;

            case 4: /// USUARIOS

                system("cls");
                muestraBannerMenuUsuario();
                printf("\n");
                printf("                                      USUARIOS\n");
                printf("                                 [1]: Mostrar todos los usuarios. \n");
                printf("                                 [2]: Agregar un usuario nuevo.\n");
                printf("                                 [3]: Dar de baja un usuario. \n");
                printf("                                 [4]: Volver al MENU ANTERIOR. \n");
                printf("\n                              ---------------------------------------\n \n");
                printf("\n                                    Seleccione una opcion: ");

                fflush(stdin);
                scanf("%d", &c2);


                switch(c2)
                {
                case 1: /// 1 Mostrar todos los usuarios.

                system("cls");

                 printf("\n=============================LISTA DE TODOS LOS USUARIOS============================\n\n");

                muestraArchivoUsuarios(ARCHIVO_USUARIOS);

                    break;

                case 2: /// 2 Agregar un usuario nuevo.

                     system("cls");

                archivoCargarDatoUsuario(ARCHIVO_USUARIOS, ARCHIVO_CUENTA_USUARIOS);

                    break;


                case 3: /// 3 Dar de baja un usuario.

                     system("cls");

                     borrarUsuario();

                     break;

                case 4: /// 4

                    break;

                default:

                printf("La opcion seleccionada es incorrecta\n");

                 break;

                }

            break;


            case 5:

                system("cls");
                muestraBannerMenuUsuario();
                printf("\n");
                printf("                                      CUENTA PERSONAL \n");
                printf("                                 [1]: Modificar alguno de sus datos personales. \n");
                printf("                                 [2]: Ver sus datos personales..\n");
                printf("                                 [3]: Volver al MENU ANTERIOR\n");
                printf("\n                              ---------------------------------------\n \n");
                printf("\n                                    Seleccione una opcion: ");

                fflush(stdin);
                scanf("%d", &c2);


                switch(c2)
                {
                case 1: /// 1 modificar alguno de sus datos personales

            system("cls");

            posicion2=retornaPosicionDNIParaModificarUsuario(ARCHIVO_USUARIOS, dni);

            modificarDatosUsuarioAeleccion(ARCHIVO_USUARIOS, posicion2);

                break;

            case 2: /// 2 Ver tus datos personales

                 system("cls");

                muestraUnUsuarioConDNI(ARCHIVO_USUARIOS, dni);

                break;

            case 3: /// 3

                break;

            default:
                system("cls");
                muestraBannerMenuUsuario();
                printf("\n");
                printf("                           La opcion seleccionada es incorrecta\n");
                break;

            }
        }
            printf("\n\nDesea volver al menu principal?");
            printf(" ESC para terminar el programa o cualquier tecla para continuar\n");
            opc=getch();


    }while(ESC != opc);

}

