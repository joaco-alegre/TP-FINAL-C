#include "libreria.archivos.h"
#include "libreria.menus.h"
#include "libreria.estructuras.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"
#include <string.h>

/// banner de´pendiendo si sos cliente o usuario

/// banner menu cliente
void muestraBannerMenuCliente(){
    printf("\n                                  ------------------------------ \n");
    printf("\n                               ---------    Menu Cliente   -------- \n");
    printf("\n                                  ------------------------------ \n\n\n\n");
}

/// banner menu usuario
void seleccioneOpcion(){

    printf("\n                                  ------------------------------ \n");
    printf("\n                             --------   Seleccione una opcion  ------- \n");
    printf("\n                                  ------------------------------ \n\n\n");

}

/// FUNCION INICIO DE SESION
///en esta funcion, se pide el DNI, una vez ingresado, se busca si es cliente o usuario, en caso de que no aparezca en
/// ninguno de los dos, se le pedira los datos para registrarse unicamente como cliente, ya que para ser un usuario nuevo
/// uno de los usuarios ya registrados tienen que darlo de alta

void InicioDeSesion(char archivoCliente[], char archivoContraseniaCliente[], char archivoContraseniaUsuario[])
{
    int num;
    int respuesta;
    char contrasenia[50];
    int flag=0;

    system("cls");
    printf("\n                                     ------------------------------ \n");
    printf("\n                                  ---------    Menu Principal   -------- \n");
    printf("\n                                     ------------------------------ \n");

    printf("\n\n\n");

    printf("                                  Ingrese su DNI para ingresar al sistema:");
    int posicion=0;
    scanf("%d", &num);

    /// aca busco si el dni esta en el archivo usuarios o cliente, si no es nada, retorna 0
    respuesta = buscarSiYaEsClienteOUsuario(archivoContraseniaCliente, archivoContraseniaUsuario, num, &posicion);

    if(respuesta == 1) /// retorna 1, es un cliente ya registrado
    {
        FILE *archi2 = fopen(archivoContraseniaCliente, "rb");
        stAccederCuentaCliente a;

        if(archi2)
        {

            do
            {
                system("cls");

                muestraBannerMenuCliente();
                printf("\n\n\n\n");


                printf("\n                             USTED YA SE ENCUENTRA REGISTRADO COMO CLIENTE                \n\n");
                printf("                                      Ingrese su contrasenia:");
                fflush(stdin);
                gets(contrasenia);

                fseek(archi2, sizeof(stAccederCuentaCliente)*(posicion-1), SEEK_SET);
                fread(&a,sizeof(stAccederCuentaCliente),1,archi2);

                if((stricmp(contrasenia,a.contrasenia) == 0)) /// hasta que no se ponga bien la contraseña, va a seguir preguntando
                {


                    menuPrincipalCliente(num);
                    flag=1;

                }
                else
                {

                    printf("\n                                  --------------------------------------------------- \n");
                    printf("\n                             --------  Contrasenia INCORRECTA - Ingrese nuevamente ------- \n");
                    printf("\n                                  --------------------------------------------------- \n\n\n");
                    printf("\n");

                    system("pause");
                }

            }while(flag==0);

            fclose(archi2);
        }


    }

    if(respuesta==0) /// no aparece en ningun archivo, ni como cliente ni como usuario, entonces le pregunta si se quiere registrar, unicamente como cliente
    {
        FILE *archi1 = fopen(archivoCliente, "rb");

        if(archi1)
        {

            /// si no encuentra al usuario le avisa y le da la opción de registrarse
            printf("\n                                  --------------------------------------- \n");
            printf("\n                             --------      Usted NO ESTA REGISTRADO ------- \n");
            printf("\n                                  --------------------------------------- \n\n\n");
            printf("\n");



            char ingresaNuevoUsuario= 's';

            printf("\n                            ------------------------------------------------------------ \n\n\n");

            printf("                                  Desea generar su usuario para utilizar nuestro sistema?              \n");
            printf("                                    Presione s para si, cualquier tecla para terminar: ");
            fflush(stdin);
            scanf("%c", &ingresaNuevoUsuario);

            if(ingresaNuevoUsuario=='s'|| ingresaNuevoUsuario=='S')
            {
                system("cls");
                                                    /// aca pregunta se piden los datos dni y contraseña para loguearse la proxima vez
                printf("\n                          ------------------------------------------------------------ \n\n\n");

                printf("                                  Por favor, ingrese sus datos para crear su cuenta                     \n\n");

                archivoCargarDatoCliente(archivoCliente, archivoContraseniaCliente);

                system("pause");
                system("cls");
                menuPrincipalCliente(num);
            }
            else /// en caso de elegir que no se quiere registrar, el programa se termina
            {
                printf("\n                              --------------------------------------- \n");
                printf("\n                             --------  Muchas gracias por visitarnos ------- \n");
                printf("\n                                  --------------------------------------- \n\n\n");
                printf("\n");
                return;

            }

            fclose(archi1);
        }
    }
///================================================================================================================
///Usuario Sistema

    if(respuesta == 2) /// el dni esta dentro del archivo usuario
    {

        FILE *archi3 = fopen(archivoContraseniaUsuario, "rb");
        stAccederCuentaUsuario b;

        do
        {
            system("cls");

            muestraBannerMenuUsuario();
            printf("\n\n\n\n");


            printf("\n                                   USTED YA SE ENCUENTRA REGISTRADO                            \n\n");
            printf("                                      Ingrese su contrasenia:");
            fflush(stdin);
            gets(contrasenia);

            fseek(archi3, sizeof(stAccederCuentaUsuario)*(posicion-1), SEEK_SET);
            fread(&b,sizeof(stAccederCuentaUsuario),1,archi3);

            if((stricmp(contrasenia,b.contrasenia) == 0)) /// si la contraseña es correcta, entra al menu usuario
            {


                menuPrincipalUsuario(num);
                flag=1;

            }
            else /// si es incorrecta, se lo vuelve a preguntar
            {

                printf("\n\n                              Contrasenia INCORRECTA, por favor ingrese una nuevamente                   \n\n");

                system("pause");
            }

        }
        while(flag==0);

        fclose(archi3);
    }

}


/// aca busco si el dni que le paso es usuario, cliente o no tiene una cuenta logueada

int buscarSiYaEsClienteOUsuario(char archivoContraseniaCliente[], char archivoContraseniaUsuario[], int dni, int *posicion)
{

    FILE *archiCliente = fopen(archivoContraseniaCliente, "rb");
    stAccederCuentaCliente a;

    int flag=0;

    if(archiCliente)
    {

        int i=0;

        while(flag==0 && fread(&a, sizeof(stAccederCuentaCliente), 1, archiCliente) > 0)
        {

            if(a.dni == dni)
            {

                flag = 1;
            }

            i++;
        }
        fclose(archiCliente);

        *posicion=i;
    }
    if(flag==0)
    {

        int i=0;

        FILE *archiUsuario = fopen(archivoContraseniaUsuario, "rb");
        stAccederCuentaUsuario b;

        if(archiUsuario)
        {

            while(flag==0 && fread(&b, sizeof(stAccederCuentaUsuario), 1, archiUsuario) > 0)
            {

                if(b.dni == dni)
                {

                    flag = 2;
                }
                i++;
            }

            fclose(archiUsuario);

            *posicion=i;
        }

    }
    return flag;
}



/// en caso de que no este el dni en ninguno de los dos archivos, se crea una cuenta como cliente si se quiere

void archivoCargarDatoCliente(char archivoPersona[], char archivoCuenta[])
{

    FILE *archi = fopen(archivoPersona, "ab");
    FILE *archi1 = fopen(archivoCuenta, "ab");
    stCliente a;
    stAccederCuentaCliente b;

    if(archi)
    {

        if(archi1)
        {

            a = cargaUnCliente();
            fwrite(&a, sizeof(stCliente), 1, archi);

            b = crearCuentaCliente();
            fwrite(&b, sizeof(stAccederCuentaCliente), 1, archi1);

            fclose(archi);
        }
        fclose(archi);
    }
}

/// funcion que devuelve el cliente nuevo cargado

stCliente cargaUnCliente()
{

    stCliente a;

    printf("\n                              Ingrese su DNI: ");
    scanf("%d", &a.dni);


    printf("\n                              Ingrese su nombre y apellido: ");
    fflush(stdin);
    gets(a.nombre);



    printf("\n                              Ingrese su telefono: ");
    fflush(stdin);
    gets(a.telefono);

    printf("\n                              Ingrese su direccion: ");
    fflush(stdin);
    gets(a.direccion);

    printf("\n                              Su rol es cliente.");
    strcpy(a.rol, "Cliente"); /// el rol ya esa elegido dependiendo quien se este creando el usuario

    return a;
}

/// funcion que devuelve el dni y contraseña para loguearse en un futuro
/// es para saber si se cargan bien los valores

stAccederCuentaCliente crearCuentaCliente()
{

    stAccederCuentaCliente a;

    printf("\n");
    printf("\n                              Ingrese el DNI del cliente nuevamente para crear una cuenta: ");
    scanf("%d", &a.dni);

    printf("\n                              Ingrese una contrasenia: ");
    fflush(stdin);
    gets(a.contrasenia);

    return a;

}


/// MENU CLIENTE 1.1
///muestra todos los autos que hay
/// estructura que muestra un solo vehiculo

void muestraUnVehiculo(stVehiculo a)
{

    printf("                           Patente:..............................: %s\n", a.patente.letras);
    printf("                           Marca:................................: %s\n", a.marca);
    printf("                           Modelo................................: %s\n", a.modelo);
    printf("                           Anio..................................: %d\n", a.anio);
    printf("                           Kilometraje...........................: %d\n", a.kms);
    printf("                           Precio del alquiler por dia...........: $%2.f\n", a.precioDeAlquilerDiario);
    printf("                           Tipo de vehiculo......................: %s\n", a.tipoVehiculo);
    printf("                           Disponibilad..........................: %d\n", a.disponibilidad);
    printf("\n");
    printf("                           ================================================================\n");

}
/// MENU CLIENTE 1.5
///archivo para mostrar todos los vehiculos disponibles
void muestraArchivoTodosLosVehiculos(char archivoVehiculos[])
{

    FILE *archi = fopen(archivoVehiculos, "rb");
    stVehiculo a;

    if(archi)
    {

        while(fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if(a.disponibilidad==1)
            {

                muestraUnVehiculo(a);
            }
        }

        fclose(archi);
    }

}

/// MENU CLIENTE 1.2

///cuento la cantidad de registros que hay en el archivo

int retornaCantidadDeRegistrosArchivo(char archivo[])
{

    int cantidad =0;
    FILE* archi = fopen(archivo,"rb");

    if(archi!=NULL)
    {
        fseek(archi,0,SEEK_END);

        cantidad = ftell(archi)/ sizeof(stVehiculo);
        fclose(archi);
    }

    return cantidad;

}
/// una vez tengo la cantidad, los paso a un arreglo din para que sea ordenado por orden de año
/// por el metodo de ordenacion por seleccion

void pasaArchivoVehiculoToArregloParaSerOrdenadoYmostrado(char archivo[])
{

    FILE *archi = fopen(archivo, "rb");
    stVehiculo a;
    int i=0;

    int cantidad = retornaCantidadDeRegistrosArchivo(archivo);

    stVehiculo *b = (stVehiculo *)malloc(sizeof(stVehiculo) * cantidad);

        if (!b){
        printf("Error al asignar memoria");
        fclose(archi);
        return NULL;
    }

    if(archi)
    {

        while(i<cantidad && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            b[i]=a;
            i++;
        }
        fclose(archi);
    }

    ordenacionPorSeleccionEstructuraVehiculoPorAnio(b, cantidad); /// ordeno el arreglo din de estructura por ordenacion de seleccion
    mostrarEstructuraVehiculo(b, cantidad); /// muestro el arreglo

}
/// las dos funciones de ordenacion por seleccion

int posicionMenorEstructuraVehiculoPorAnio(stVehiculo a[], int posicion, int validos)
{

    int menor = a[posicion].anio;
    int posMenor = posicion;
    int i=posicion + 1;

    while(i<validos)
    {

        if(menor > a[i].anio)
        {

            menor = a[i].anio;
            posMenor = i;
        }
        i++;

    }
    return posMenor;
}


void ordenacionPorSeleccionEstructuraVehiculoPorAnio(stVehiculo a[], int validos)
{

    int posMenor;
    int i=0;
    int aux=0;

    while(i<validos-1)
    {

        posMenor = posicionMenorEstructuraVehiculoPorAnio(a,i,validos);
        aux = a[posMenor].anio;
        a[posMenor].anio = a[i].anio;
        a[i].anio=aux;

        i++;
    }
}

/// MENU CLIENTE 1.1
/// muestro todas las estructuras, llamando a la funcion de mostrar un solo vehiculo

void mostrarEstructuraVehiculo(stVehiculo a[], int validos)
{

    for(int i=0; i<validos; i++)
    {

        muestraUnVehiculo(a[i]);

    }
}

/// MENU CLIENTE 1.4
/// funcion para mostrar ordenandamente los auntos menores de 5 años de antiguedad
/// es muy parecida a la funcion anterior,

void pasaArchivoVehiculoToArregloParaSerOrdenadoYmostradoMenores5anios(char archivo[])
{

    FILE *archi = fopen(archivo, "rb");
    stVehiculo a;
    int i=0;

    int cantidad = retornaCantidadDeRegistrosArchivo(archivo);

    stVehiculo *b = (stVehiculo *)malloc(sizeof(stVehiculo) * cantidad);

        if (!b)
    {
        printf("Error al asignar memoria");
        fclose(archi);
        return NULL;
    }

    if(archi)
    {

        while(i<cantidad && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if((2024 - a.anio) <= 5)
            {

                b[i]=a;
                i++;
            }

        }
        fclose(archi);
    }

    ordenacionPorSeleccionEstructuraVehiculoPorAnio(b, i);
    mostrarEstructuraVehiculo(b, i);

}

/// MENU CLIENTE 1.5
///muestro todos los vehiculos disponibles, es decir que su disponibilidad sea 1

void muestraArchivoTodosLosVehiculosDisponiblesHoy(char archivoVehiculos[])
{

    FILE *archi = fopen(archivoVehiculos, "rb");
    stVehiculo a;

    if(archi)
    {

        while(fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if(a.disponibilidad == 1)
            {

                muestraUnVehiculo(a);

            }
        }

        fclose(archi);
    }

}

/// MENU CLIENTE 1.7
/// muestra solo un vehiculo.
/// pido las letras y los numeros de la patente
/// primero me fijo si existe esa patente, y despues si la muestro

void verInformacionDeUnVehiculo(char archivoVehiculos[])
{


    char letras[10];
    char numeros[10];
    int flag=0;
    int num1;
    int posicion;

    do
    {

        muestraBannerMenuCliente();

        printf("\n");
        printf("                     Ingrese la patente del vehiculo para ver su informacion\n\n");
        printf("                     Letras de la patente: ");
        fflush(stdin);
        gets(letras);

        printf("                     Numeros de la patente: ");
        fflush(stdin);
        gets(numeros);

        printf("\n");
        fflush(stdin);
        strcat(letras, numeros);

        /// aca me fijo si existe la patente

        num1=existeOnoPatenteLetraYNumero(archivoVehiculos, letras);

        if(num1 == 1)  ///si existe, abro el archivo, y busco en que posicion del archivo de vehiculos esta la patente
        {

            posicion = conocerPosicionDeLaPatenteEnElArchivo(archivoVehiculos, letras);  /// busco posicion

            muestraVehiculoAEleccion(archivoVehiculos, posicion); /// aca muestro esa info

            flag=1;
        }
        else  /// si la patente no existe, vuelve a pedirle que la ingrese nuevamente
        {

            printf("\n                  La patente no existe, por favor ingresar una nuevamente\n\n");
            system("pause");
            system("cls");
        }

    }
    while(flag==0);

}

/// me fijo si existe las letras y los numeros

int existeOnoPatenteLetraYNumero(char archivo[], char letra[])
{

    FILE *archi = fopen(archivo, "rb");
    stVehiculo a;
    int flag = 0;

    if(archi)
    {

        while(flag==0 && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            char auxPatente[10];
            strcpy(auxPatente, a.patente.letras);
            if(stricmp(letra, auxPatente) == 0)
            {

                flag=1;

            }
        }

        fclose(archi);
    }
    return flag;
}


/// busco en que posicion del archivo esta
int conocerPosicionDeLaPatenteEnElArchivo(char archivo[], char letra[])
{

    FILE *archi=fopen(archivo, "rb");
    stVehiculo a;
    int flag=0;
    int i=0;

    if(archi)
    {

        while(flag==0 && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if(strcmpi(letra, a.patente.letras)== 0)
            {

                flag = 1;

            }

            i++;
        }


        fclose(archi);
    }
    return i;
}


/// muestro ese vehiculo que se paso

void muestraVehiculoAEleccion(char archivo[], int pos)
{
    FILE* archi = fopen(archivo, "rb");
    stVehiculo a;

    if(archi)
    {
        fseek(archi, sizeof(stVehiculo)*(pos-1), SEEK_SET);

        fread(&a,sizeof(stVehiculo),1,archi);

    }
    fclose(archi);

    muestraUnVehiculo(a);
}

/// MENU CLIENTE 1.2)
/// Ver listado de vehiculos por orden de precio.
/// paso todos a un arreglo dinamico, despues los ardeno por orden de precio por el metodo de ordenamiento por seleccion

void mostrarVehiculosPorOrdenDePrecio(char archivo[])
{

    FILE *archi = fopen(archivo, "rb");
    stVehiculo a;
    int cantidad;
    int i=0;

    cantidad = retornaCantidadDeRegistrosArchivo(archivo);

    stVehiculo *b = (stVehiculo *)malloc(sizeof(stVehiculo) * cantidad);

        if (!b)
    {
        printf("Error al asignar memoria");
        fclose(archi);
        return NULL;
    }

    if(archi)
    {

        while(i<cantidad && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            b[i]=a;
            i++;
        }
        fclose(archi);
    }

    ordenacionPorSeleccionEstructuraVehiculoPorPrecio(b, cantidad);
    mostrarEstructuraVehiculo(b, cantidad);
}

/// las siguientes dos funciones son para ordenar el arreglo segun precio

int posicionMenorEstructuraVehiculoPorPrecio(stVehiculo a[], int posicion, int validos)
{

    int menor = a[posicion].precioDeAlquilerDiario;
    int posMenor = posicion;
    int i=posicion + 1;

    while(i < validos)
    {

        if(menor > a[i].precioDeAlquilerDiario)
        {

            menor = a[i].precioDeAlquilerDiario;

            posMenor = i;
        }
        i++;

    }
    return posMenor;
}


void ordenacionPorSeleccionEstructuraVehiculoPorPrecio(stVehiculo a[], int validos)
{

    int posMenor;
    int i=0;
    int aux=0;

    while(i<validos-1)
    {

        posMenor=posicionMenorEstructuraVehiculoPorPrecio(a,i,validos);
        aux = a[posMenor].precioDeAlquilerDiario;
        a[posMenor].precioDeAlquilerDiario=a[i].precioDeAlquilerDiario;
        a[i].precioDeAlquilerDiario=aux;

        i++;
    }
}

/// retorno la cantidad de autos disponilbes, es decir con disponibilidad 1
/// para saber el tamaño del arreglo

int retornaCantidadDeRegistrosArchivoVehiculosDisponibles(char archivo[])
{

    FILE* archi = fopen(archivo,"rb");
    stVehiculo a;
    int cantidad=0;

    if(archi)
    {
        while(fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if(a.disponibilidad == 1)
            {

                cantidad++;
            }
        }

        fclose(archi);
    }

    return cantidad;
}

/// aca invierto la estructura para que quede ordenado al reves de como lo deja el ordenamiento por seleccion
void invertirEstructuraVehiculo(stVehiculo a[], int validos)
{

    stVehiculo aux;
    int i=0;
    int j = validos - 1;

    while(i<validos/2)
    {

        aux = a[i];
        a[i] = a[j];
        a[j] = aux;

        i++;
        j--;
    }
}

/// MENU CLIENTE 1.6)
/// Ver vehiculos disponibles el dia de hoy ordenados por precio
/// despues lo doy vuelta al arreglo para que primero queden los mas baratos

void mostrarVehiculosPorOrdenDePrecioDisponibles(char archivo[])
{

    FILE *archi = fopen(archivo, "rb");
    stVehiculo a;
    int cantidad;
    int i=0;

    cantidad = retornaCantidadDeRegistrosArchivoVehiculosDisponibles(archivo); /// retorna cantidad de vehiculos disponibles

    stVehiculo *b = (stVehiculo *)malloc(sizeof(stVehiculo) * cantidad);

        if (!b)
    {
        printf("Error al asignar memoria");
        fclose(archi);
        return NULL;
    }

    if(archi)
    {

        while(i<cantidad && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if(a.disponibilidad == 1)
            {
                b[i]=a;
                i++;
            }
        }
        fclose(archi);
    }

    ordenacionPorSeleccionEstructuraVehiculoPorPrecio(b, cantidad); /// ordena el arreglo
    invertirEstructuraVehiculo(b, cantidad); /// lo da vuelta para que queden los mas baratos arriba
    mostrarEstructuraVehiculo(b, cantidad); /// lo muestra
}


/// MENU CLIENTE 3.2
///modificar alguno de sus datos personales.
/// buscamos la posicion del dni en el archivo, y lo modificamos

void modificarDatosClienteAeleccion(char archivo[], int pos)
{
    FILE* archi = fopen(archivo, "r+b");
    stCliente a;

    if(archi)
    {
        fseek(archi, sizeof(stCliente)*(pos-1), SEEK_SET);
        fread(&a,sizeof(stCliente),1,archi);

        a = modificarDatosCliente(a);

        fseek(archi, sizeof(stCliente)*(-1), SEEK_CUR);
        fwrite(&a,sizeof(stCliente),1,archi);

        fclose(archi);
    }
}

/// funcion para modificar los datos
stCliente modificarDatosCliente(stCliente a)
{
    system("cls");

    system("cls");
    muestraBannerMenuCliente();
    printf("\n\n                                   Estos son sus datos actuales\\n\n\n");


    muestraUnCliente(a);

    system("pause");

    char nombre = 'n';
    char telefono = 'n';
    char direccion = 'n';

    printf("                                    El DNI es un dato inmodificable\n");


    printf("\n                                    Desea modificar su nombre? (s/n): ");
    fflush(stdin);
    scanf("%c", &nombre);

    if(nombre=='s'|| nombre== 'S')
    {
        printf("                                    Ingrese el NUEVO nombre: ");
        fflush(stdin);
        gets(a.nombre);
    }

    printf("\n                                    Desea Modificar el telefono?(s/n): ");
    fflush(stdin);
    scanf("%c",&telefono);
    if (telefono == 's' || telefono=='S')
    {
        printf("                                    Ingrese el NUEVO telefono: ");
        fflush(stdin);
        gets(a.telefono);
    }


    printf("\n                                    Desea Modificar la direccion?(s/n): ");
    fflush(stdin);
    scanf("%c",&direccion);
    if (direccion == 's' || direccion=='S')
    {

        printf("                                    Ingrese la NUEVA direccion: ");
        fflush(stdin);
        gets(a.direccion);
    }


    printf("\n                                     El rol es un dato inmodificable \n\n\n");

    system("pause");

    system("cls");

    printf("\n                                     Asi quedaron modificados los datos\n\n\n\n");
    muestraUnCliente(a);

    return a;
}

/// aca muestro simplemente un solo cliente
void muestraUnCliente(stCliente a)
{

    printf("\n");
    printf("                                  =============================================\n");
    printf("                                        DNI...........: %d\n", a.dni);
    printf("                                        Nombre........: %s\n", a.nombre);
    printf("                                        Telefono......: %s\n", a.telefono);
    printf("                                        Direccion.....: %s\n", a.direccion);
    printf("                                        Rol...........: %s\n", a.rol);
    printf("                                   =============================================\n");

}

/// aca retorno la posicion de ese dni en el archivo
int retornaPosicionDNIParaModificarCliente(char archivo[], int dni)
{
    int i=0;
    int flag=0;

    system("cls");
    muestraBannerMenuCliente();

    FILE *archi = fopen(archivo, "rb");
    stCliente a;

    if(archi)
    {

        while(flag==0 && fread(&a, sizeof(stCliente), 1, archi) > 0)
        {

            if(dni==a.dni)
            {

                flag=1;
            }
            i++;
        }
        fclose(archi);
    }
    return i;
}


///MENU CLIENTE 2.1)
/// primero cargamos un solo alquiler y despues una vez que se confirma el alquiler, se lo pasa al archivo
/// retornamos la estructura alquiler ya cargada

stAlquiler hacerUnAlquiler(char vehiculos[], int dni){

    stAlquiler a;
    int cantDias;
    char letrasPatente[20];
    char numerosPatente[20];

    printf("\n=========Registrar un alquiler de vehiculo========\n\n");

     printf("\nIngrese las letras de la patente: ");
    fflush(stdin);
    gets(letrasPatente);

    printf("\nIngrese los numeros de la patente: ");
    fflush(stdin);
    gets(numerosPatente);

    fflush(stdin);
    strcat(letrasPatente, numerosPatente);

    a.dniCliente=dni;

    printf("\nIngrese el DIA de inicio del alquiler del auto: ");
    scanf("%d", &a.fechaInicio.dia);

    printf("\nIngrese el MES de inicio del alquiler del auto: ");
    scanf("%d", &a.fechaInicio.mes);

    printf("\nIngrese el ANIO de inicio del alquiler del auto: ");
    scanf("%d", &a.fechaInicio.anio);

    ///=============================================================

    printf("\nIngrese el DIA de fin del alquiler del auto: ");
    scanf("%d",&a.fechaFin.dia);

    printf("\nIngrese el MES de fin del alquiler del auto: ");
    scanf("%d",&a.fechaFin.mes);

    printf("\nIngrese el ANIO de fin del alquiler del auto: ");
    scanf("%d",&a.fechaFin.anio);

    cantDias=(a.fechaFin.anio - a.fechaInicio.anio) * 365 + (a.fechaFin.mes - a.fechaInicio.mes) * 30 + (a.fechaFin.dia - a.fechaInicio.dia);

    FILE *archi = fopen(vehiculos,"r+b");
    stVehiculo v;

    float precioDiario;
    float precioTotal;
    int flag=1;

    if(archi)
    {
        while((flag==1) && (fread(&v,sizeof(stVehiculo),1,archi)>0))
        {
            char patenteAux[20];
            strcpy(patenteAux,v.patente.letras);
            if(strcmpi(patenteAux, letrasPatente)==0)
            {
                flag=0;
                precioDiario=v.precioDeAlquilerDiario;
                strcpy(a.vehiculo.letras,letrasPatente);
                fseek(archi,(-1)*sizeof(stVehiculo),SEEK_CUR);
                v.disponibilidad=0;
                fwrite(&v,sizeof(stVehiculo),1,archi);

            }
        }

         fclose(archi);
    }

    if(flag==0)
    {
        precioTotal = (float)cantDias * (float)precioDiario;
        a.precioTotal = precioTotal;
        printf("\nEl precio total del alquiler es: %0.2f", precioTotal);
        strcpy(a.estado,"activo");
    }else
    {
        printf("\n\nNo se pudo realizar el alquiler\n");
    }

    return a;
}

     /// Si el usuario confirma que desea realizar el alquiler, el sistema pasa el alquiler al archivo de alquileres
    void agregarAlquiler(char archivoAlquileres[], int dni)
    {

    FILE *archi=fopen(archivoAlquileres, "ab");
    stAlquiler a;

    if(archi)
    {
        a=hacerUnAlquiler(ARCHIVO_VEHICULOS, dni);
        fwrite(&a, sizeof(stAlquiler),1,archi);
    }

    fclose(archi);
}



/// cambia la disponibilidad del vehiculo a 0, cuando se alquila
void modificarDisponibilidadVehiculoAlquilado(char archivoVehiculos[], stAlquiler alquilado)
{
    FILE *archi = fopen(archivoVehiculos, "r+b");
    stVehiculo v;

    if(archi)
    {
        while(fread(&v, sizeof(stVehiculo), 1, archi) > 0)
        {
            if(strcmpi(v.patente.letras, alquilado.vehiculo.letras)==0)
            {
                v.disponibilidad=0;

            }

        }
        fclose(archi);
    }
}



/// aca se consulta al usuario si desea confirmar el alquiler, en caso contrario se cancela
void confirmaAlquiler(char archivoAlquileres[])
{

    char confirmacion;
    printf("¿Desea confirmar el alquiler? (S/N): ");
    scanf(" %c", &confirmacion);

    if (confirmacion == 's' || confirmacion =='S' )
    {
        ///agregarAlquiler(archivoAlquileres);
       /// ingresarNuevoAlquiler(archivoAlquileres);
    }
    else
    {
        printf("Alquiler cancelado.\n");
        return;
    }
}

/// aca se muestra todo el archivo de alquileres
/// verificamos que se cargue bien los datos
void muestraArchivoAlquileres(char archivo[])
{

    FILE *archi = fopen(archivo, "rb");
    stAlquiler a;

    if(archi)
    {
        while(fread(&a,sizeof(stAlquiler),1,archi)>0)
        {

            muestraUnAlquiler(a);
        }

        fclose(archi);
    }
}

///Muestra el ultimo alquiler realizado por un cliente
///apenas registras el alquiler, muestra el ultimo alquiler

void muestraArchivoUltimoAlquilerCliente(char archivo[], int dni)
{

   FILE *archi=fopen(archivo, "rb");
    stAlquiler a;
    int i=0;

    if(archi){

            ///i=fseek(archi,0,SEEK_END)-1;
            while(fread(&a,sizeof(stAlquiler),1,archi)>0){

                if(dni==a.dniCliente && strcmpi(a.estado,"activo") == 0){

                    mostrarDatosAlquiler(a);
                    i++;
                }
            }
     fclose(archi);
    }
        printf("la cantidad de alquileres que tiene activos son: %d", i);
}
///muestra un alquiler

void muestraUnAlquiler (stAlquiler a)
{
    printf("\nEstos son los datos de su alquiler;");
    printf("\nFecha de inicio...............:%d / %d / %d", a.fechaInicio.dia, a.fechaInicio.mes, a.fechaInicio.anio);
    printf("\nFecha de finalizacion.........:%d / %d / %d", a.fechaFin.dia, a.fechaFin.mes, a.fechaFin.anio);
    printf("\nPatente del vehiculo..........:%s", a.vehiculo.letras);
    printf("\nPrecio Total..................:%.2f",a.precioTotal);
    printf("\nEstado........................:%s", a.estado);
    printf("\n=====================================================\n");
}

/// funcion que muestra todos los vehiculos
void muestraArchivoTodosLosVehiculos1(char archivoVehiculos[])
{

    FILE *archi = fopen(archivoVehiculos, "rb");
    stVehiculo a;

    if(archi)
    {

        while(fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            muestraUnVehiculo(a);
        }

        fclose(archi);
    }

}

/// MENU CLIENTE 2.3
///muestra todos los alquileres segun DNI
 void mostraAlquileresDeUnDNI(char archivoAlquileres[], int dni){

   FILE *archi=fopen(archivoAlquileres, "rb");
    stAlquiler a;
    int i=0;

    if(archi){

            while(fread(&a,sizeof(stAlquiler),1,archi)>0){

                if(dni==a.dniCliente){

                    mostrarDatosAlquiler(a);
                    i++;
                }
            }
     fclose(archi);
    }

  printf("\n\nLa cantidad de alquileres realizados es: %d", i);
}


/// MENU 3.1
///mostramos un solo cliente
/// en este caso el cliente quiere ver sus datos personales solamente
 void muestraUnClienteConDNI(char archivoCliente[], int dni){

    FILE *archi=fopen(archivoCliente, "rb");
    stCliente a;
    int flag=0;

    if(archi){

        while(flag==0 && fread(&a, sizeof(stCliente), 1, archi) > 0){

            if(dni==a.dni){

                muestraUnCliente(a);
                flag=1;
            }
        }

        fclose(archi);
    }

    }

    ///aca se muestra los vehicluos ocupados, es decir no disponibles
    void muestraArchivoTodosLosVehiculosNoDisponiblesHoy(char archivoVehiculos[]){

    FILE *archi = fopen(archivoVehiculos, "rb");
    stVehiculo a;

    if(archi){

        while(fread(&a, sizeof(stVehiculo), 1, archi) > 0){

            if(a.disponibilidad == 0){

            muestraUnVehiculo(a);

            }
        }

        fclose(archi);
    }

    }

/// muestra todos los alquileres con estado "activo"
void muestraArchivoAlquileresActivos(char archivo[]){

    FILE *archi = fopen(archivo, "rb");
    stAlquiler a;

    if(archi){
        while(fread(&a,sizeof(stAlquiler),1,archi)>0){

            if(strcmpi(a.estado,"activo")==0){

            muestraUnAlquiler(a);
            }
        }

        fclose(archi);
    }
}
/// modificamos un alquiler, recibe el dni y te muestra la cantidad de alquileres activos de ese dni
/// para modificar alguno, tiene que poner la patente de ese alquiler
void modificarDatosAlquilerAeleccion(char archivo[], int dni)
{
    char letras[10];
    char numeros[10];
    int pos;
    int num;
    int flag=0;
    stAlquiler a;
    int resultado;

     resultado=retornaSiDNIEstaEnArchivoAlquiler(archivo, dni);

    if(resultado==1){

        do{
            system("cls");

         printf("estos son sus alquileres activos\n");

        muestraArchivoUltimoAlquilerCliente(ARCHIVO_ALQUILERES, dni);
        printf("\n\n");
        system("pause");
        printf("\n\n");

        printf("ingrese la patente del alquiler a modificar:\n");
        printf("ingrese las letras de la patente: ");
        fflush(stdin);
        gets(letras);
        printf("\ningrese los numeros de la patente: ");
        fflush(stdin);
        gets(numeros);

        fflush(stdin);
        strcat(letras, numeros);

        num=existeOnoPatenteLetraYNumeroAlquiler(archivo, letras);

        if(num==1){

        FILE* archi = fopen(archivo, "r+b");

            if(archi){

                pos=conocerPosicionDeLaPatenteEnElArchivoAlquiler(archivo, letras);

                fseek(archi, sizeof(stAlquiler)*(pos-1), SEEK_SET);
                fread(&a,sizeof(stAlquiler),1,archi);

                a = modificarDatosUnAlquiler(a, ARCHIVO_VEHICULOS, letras);

                fseek(archi, sizeof(stAlquiler)*(-1), SEEK_CUR);
                fwrite(&a,sizeof(stAlquiler),1,archi);

                flag=1;

            fclose(archi);
          }

       }else{

       printf("Patente incorrecta, por favor intente de vuelta\n");

        system("pause");
       }

    }while(flag==0);
}
else{

    printf("\n usted no tiene ningun alquiler\n");
}
}

/// funcion para modificar los datos del alquiler
/// retorna el alquiler modificado
stAlquiler modificarDatosUnAlquiler(stAlquiler a, char archivoVehiculos[], char letras[])
{
    system("cls");
    muestraBannerMenuCliente();
    printf("\n\n                                   Estos son sus datos actuales\\n\n\n");


    muestraUnAlquiler(a);

    system("pause");

    char fechaI = 'n';
    char fechaF = 'n';
    int cantDias;
    float precioDiario;
    float precioTotal;
    int pos2;

    printf("                                      La PATENTE es un dato inmodificable\n");


    printf("\n                                    Desea modificar la fecha de inicio? (s/n): ");
    fflush(stdin);
    scanf("%c", &fechaI);

    if(fechaI=='s'|| fechaI== 'S')
    {
        printf("                                    Ingrese la NUEVA fecha de inicio: ");
        printf("\n                                    Ingrese el dia de inicio: ");
        scanf("%d", &a.fechaInicio.dia);
        printf("\n                                    Ingrese el mes de inicio: ");
        scanf("%d", &a.fechaInicio.mes);
        printf("\n                                    Ingrese el anip de inicio: ");
        scanf("%d", &a.fechaInicio.anio);
    }

    printf("\n                                    Desea Modificar la fecha de finalizacion?(s/n): ");
    fflush(stdin);
    scanf("%c",&fechaF);
    if (fechaF == 's' || fechaF == 'S')
    {
        printf("                                    Ingrese la NUEVA fecha de finalizacion: ");
        printf("\n                                    Ingrese el dia de finalizacion: ");
        scanf("%d", &a.fechaFin.dia);
        printf("\n                                    Ingrese el mes de finalizacion: ");
        scanf("%d", &a.fechaFin.mes);
        printf("\n                                    Ingrese el anio de finalizacion: ");
        scanf("%d", &a.fechaFin.anio);

    }

    FILE *archi1=fopen(archivoVehiculos, "rb");
    stVehiculo b;

    if(archi1){

    pos2=conocerPosicionDeLaPatenteEnElArchivoVehiculo(archivoVehiculos, letras);

                fseek(archi1, sizeof(stVehiculo)*(pos2-1), SEEK_SET);
                fread(&b,sizeof(stVehiculo),1,archi1);

                precioDiario=b.precioDeAlquilerDiario;

     cantDias=(a.fechaFin.anio - a.fechaInicio.anio) * 365 + (a.fechaFin.mes - a.fechaInicio.mes) * 30 + (a.fechaFin.dia - a.fechaInicio.dia);

      precioTotal = (float)cantDias * (float)precioDiario;
      a.precioTotal = precioTotal;

     printf("                                    El precio del alquiler modificado es: $ %0.2f\n\n", a.precioTotal);

    system("pause");

    system("cls");

    printf("\n                                     Asi quedaron modificados los datos\n\n\n\n");

    fclose(archi1);
    }

    muestraUnAlquiler(a);


    return a;
}

/// nos fijamos si existe ese esa patente primero, devuelve un flag
int existeOnoPatenteLetraYNumeroAlquiler(char archivo[], char letra[])
{

    FILE *archi = fopen(archivo, "rb");
    stAlquiler a;
    int flag = 0;

    if(archi)
    {

        while(flag==0 && fread(&a, sizeof(stAlquiler), 1, archi) > 0)
        {

            char auxPatente[10];
            strcpy(auxPatente, a.vehiculo.letras);
            if(stricmp(letra, auxPatente) == 0)
            {

                flag=1;

            }
        }

        fclose(archi);
    }
    return flag;
}

/// nos fijamos en que posicion esta la patente dentro del archivo alquiler
///devuelve la posicion
int conocerPosicionDeLaPatenteEnElArchivoAlquiler(char archivo[], char letra[])
{

    FILE *archi=fopen(archivo, "rb");
    stAlquiler a;
    int flag=0;
    int i=0;

    if(archi)
    {

        while(flag==0 && fread(&a, sizeof(stAlquiler), 1, archi) > 0)
        {

            if(strcmpi(letra, a.vehiculo.letras)== 0)
            {

                flag = 1;

            }

            i++;
        }


        fclose(archi);
    }
    return i;
}
/// aca damos de baja un alquiler
/// pasa de activo a inactivo simplemente
    void darDeBajaUnAlquiler(char archivoAlquiler[],char archivoVehiculo[], int dni){

    char letras[10];
    char numeros[10];
    int pos;
    int num;
    int flag=0;
    stAlquiler a;
    char opc;
    int resultado;
    int pos1;
    int pos2;

     resultado=retornaSiDNIEstaEnArchivoAlquiler(archivoAlquiler,dni);

    if(resultado==1){

        do{

        system("cls");

        printf("estos son sus alquileres activos\n");

        muestraArchivoUltimoAlquilerCliente(ARCHIVO_ALQUILERES, dni);

        printf("\n\n");
        system("pause");
        printf("\n\n");

        printf("ingrese la patente del alquiler a dar de baja: \n");
        printf("ingrese las letras de la patente: ");
        fflush(stdin);
        gets(letras);
        printf("\ningrese los numeros de la patente: ");
        fflush(stdin);
        gets(numeros);

        fflush(stdin);
        strcat(letras, numeros);

        num=existeOnoPatenteLetraYNumeroAlquiler(archivoAlquiler, letras);

            if(num==1){

            FILE* archi = fopen(archivoAlquiler, "r+b");

                if(archi){

                    pos=conocerPosicionDeLaPatenteEnElArchivoAlquiler(archivoAlquiler, letras);

                    printf("\n desea confirmar la baja?(s/n): ");
                    fflush(stdin);
                    scanf("%c", &opc);

                    if(opc=='s' || opc=='S'){

                    FILE *archi1 = fopen(archivoVehiculo, "r+b");
                    stVehiculo b;

                        pos1=conocerPosicionDeLaPatenteEnElArchivoAlquiler(archivoAlquiler, letras);

                        fseek(archi, sizeof(stAlquiler)*(pos-1), SEEK_SET);
                        fread(&a,sizeof(stAlquiler),1,archi);

                        strcpy(a.estado,"inactivo");

                        fseek(archi, sizeof(stAlquiler)*(-1), SEEK_CUR);
                        fwrite(&a,sizeof(stAlquiler),1,archi);

                        printf("la baja se realizo con exito\n");


                  if(archi1){

                pos2=conocerPosicionDeLaPatenteEnElArchivoVehiculo(archivoVehiculo, letras);

                 fseek(archi1, sizeof(stVehiculo)*(pos2-1), SEEK_SET);
                fread(&b,sizeof(stVehiculo),1,archi1);

                b.disponibilidad=1;

                fseek(archi1, sizeof(stVehiculo)*(-1), SEEK_CUR);
                fwrite(&b,sizeof(stVehiculo),1,archi1);

                fclose(archi1);
                    }
                        flag=1;
                    }

                fclose(archi);
            }

            }else{

            printf("Patente incorrecta, por favor intente de vuelta\n");
            system("pause");

            }

        }while(flag==0);
    }
    else{

         printf("\n usted no tiene ningun alquiler\n");
    }
}

/// necesitamos esto, ya que una vez que se cancela el alquiler, se pone en 1 la disponibilidad del vehiculo nuevamente
    int conocerPosicionDeLaPatenteEnElArchivoVehiculo(char archivo[], char letra[])
{

    FILE *archi=fopen(archivo, "rb");
    stVehiculo a;
    int flag=0;
    int i=0;

    if(archi)
    {

        while(flag==0 && fread(&a, sizeof(stVehiculo), 1, archi) > 0)
        {

            if(strcmpi(letra, a.patente.letras)== 0)
            {

                flag = 1;

            }

            i++;
        }


        fclose(archi);
    }
    return i;
}

/// nos fijamos si el dni tiene algun alquiler
    int retornaSiDNIEstaEnArchivoAlquiler(char archivo[], int dni){

    FILE *archi=fopen(archivo, "rb");
    stAlquiler a;
    int flag=0;

    if(archi){

        while(flag==0 && fread(&a, sizeof(stAlquiler), 1, archi) > 0){

            if(a.dniCliente==dni){

                flag=1;
            }
        }
        fclose(archi);
    }

    return flag;

    }

