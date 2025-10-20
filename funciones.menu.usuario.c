#include "libreria.archivos.h"
#include "libreria.menus.h"
#include "libreria.estructuras.h"
#include "funciones.menu.cliente.h"
#include "funciones.menu.usuario.h"
#include <conio.h>
#include <string.h>

#define ESC 27


/// hay algunas funciones que se usaron tanto en el menu de clientes, como en el menu usuario, como por ejemplo mostrar
///todos los vehiculos, mostrar vehiculos segun precio o antiguedad, o mostrar un cliente
/// Por lo tanto, reutilizamos esas funciones y seguramente se encuentren en el apartado de funciones del menu cliente


/// banner del menu cliente
void muestraBannerMenuUsuario(){
    printf("\n                                  ------------------------------ \n");
    printf("\n                               ---------    Menu Usuario   -------- \n");
    printf("\n                                  ------------------------------ \n\n\n\n");
}

/// MENU USUARIO 1.2
/// funcion de cargar un solo auto, retorna un solo vehiculo ya cargado
stVehiculo cargaUnVehiculo(){

    stVehiculo a;

    printf("\n                           Ingrese las letras de la patente del vehiculo (Ejemplo ABC):  " );
    fflush(stdin);
    gets(a.patente.letras);

    printf("\n                             Ingrese los numeros de la patente del vehiculo (Ejemplo 123): ");
    fflush(stdin);
    gets(a.patente.numeros);

    printf("\n                             Ingrese la marca del vehiculo ( FIAT - RENAULT - VOLSWAGEN - FORD):  ");
    fflush(stdin);
    gets(a.marca);

     printf("\n                             Ingrese el modelo del vehiculo: ");
    fflush(stdin);
    gets(a.modelo);

    printf("\n                             Ingrese el anio del vehiculo: ");
    scanf("%d", &a.anio);

     printf("\n                             Ingrese el kilometraje del vehiculo: ");
     scanf("%d", &a.kms);

    printf("\n                             Ingrese el precio de alquiler diario del vehiculo: ");
    scanf("%f", &a.precioDeAlquilerDiario);

    printf("\n                             Ingrese el tipo de vehiculo (AUTO - CAMIONETA): ");
    fflush(stdin);
    gets(a.tipoVehiculo);

    a.disponibilidad = 1;


    return a;

    }

    /// le cargo vehiculos, la cantidad que quiera, al archivo
    /// usando la funcion anterior
void agregarVehiculos(char archivoVehiculos[]){

    FILE *archi = fopen(archivoVehiculos, "ab");
    stVehiculo a;

    char opc;

    if(archi){

        do{
            system("cls");

        a=cargaUnVehiculo();

        fwrite(&a, sizeof(stVehiculo), 1, archi);

        printf("\n desea seguir cargando vehiculos? ESC para salir o cualquier tecla para continuar\n");
        opc = getch();

        }while(ESC != opc);

        fclose(archi);
    }

    }


/// MENU USUARIO 1.3
/// modifico los datos de un vehiculo
     void modificarDatosVehiculoAeleccion(char archivo[], int pos)
{
    FILE* archi = fopen(archivo, "r+b");
    stVehiculo a;

    if(archi)
    {
        fseek(archi, sizeof(stVehiculo)*(pos-1), SEEK_SET);
        fread(&a,sizeof(stVehiculo),1,archi);

        a = modificarDatosVehiculo(a);

        fseek(archi, sizeof(stVehiculo)*(-1), SEEK_CUR);
        fwrite(&a,sizeof(stVehiculo),1,archi);

         fclose(archi);
    }
}

        /// elijo los datos a modificar, menos la patente que no se puede
        stVehiculo modificarDatosVehiculo(stVehiculo a)
{
        printf("\n                       Estos son los datos actuales\n");
        muestraUnVehiculo(a);

        char marca = 'n';
        char modelo = 'n';
        char anio = 'n';
        char kms = 'n';
        char precio = 'n';
        char tipo = 'n';
        char disponibilidad = 'n';

        printf("\n                         La patente es un dato inmodificable\n");

        printf("                         Desea cambiar la marca?(S o N): ");
        fflush(stdin);
        scanf("%c",&marca);
        if (marca == 's'|| marca=='S'){
            printf("                         Ingrese NUEVA marca: ");
            fflush(stdin);
            gets(a.marca);
        }


        printf("\n                         Desea Modificar el modelo?(S o N): ");
        fflush(stdin);
        scanf("%c",&modelo);
        if (modelo == 's' || modelo=='S'){
            printf("                         Ingrese el NUEVO modelo: ");
            fflush(stdin);
            gets(a.modelo);
        }


        printf("\n                         Desea Modificar el anio?(S o N): ");
        fflush(stdin);
        scanf("%c",&anio);
        if (anio == 's'|| anio=='S'){
            printf("                         Ingrese el NUEVO anio: ");
           scanf("%d", &a.anio);
        }

        printf("\n                         Desea Modificar el kilometraje?(S o N): ");
        fflush(stdin);
        scanf("%c",&kms);
        if (kms == 's' || kms=='S'){
            printf("                         Ingrese el NUEVO kilometraje: ");
           scanf("%d", &a.kms);
        }

         printf("\n                         Desea Modificar el precio?(S o N): ");
        fflush(stdin);
        scanf("%c",&precio);
        if (precio == 's'|| precio=='S'){
            printf("                         Ingrese el NUEVO precio:");
           scanf("%f", &a.precioDeAlquilerDiario);
        }

         printf("\n                         Desea Modificar el tipo de vehiculo?(S o N): ");
        fflush(stdin);
        scanf("%c",&tipo);
        if (tipo == 's' || tipo=='S'){
            printf("                         Ingrese el NUEVO tipo de vehiculo: ");
            fflush(stdin);
            gets(a.tipoVehiculo);
        }

        printf("\n                         Desea cambiar la disponibilidad?(S o N): ");
        fflush(stdin);
        scanf("%c",&disponibilidad);
        if (disponibilidad == 's'|| disponibilidad=='S'){
            printf("                         Ingrese NUEVA disponibilidad (1-disponible   0-no disponible): ");
            fflush(stdin);
            scanf("%d",&a.disponibilidad);
        }

        printf("\n                           Asi quedaron modificados los datos\n");
        muestraUnVehiculo(a);

return a; /// retorno el vehiculo ya modificado
}

    /// retorna la posicion en el archivo, para saber en que posicion se encuentra ese vehiculo
    int retornaPosicionParaModificarVehiculo(char archivoVehiculo[]){

    char letras[10];
    char numeros[10];
    int num;
    int i=0;
    char opcion;
    int flag=0;

    do{
        system("cls");

        printf("\n                       Ingrese las 3 letras de la patente: ");
        fflush(stdin);
        gets(letras);

        printf("\n                       Ingrese los 3 numeros de la patente: ");
        fflush(stdin);
        gets(numeros);

        fflush(stdin);
        strcat(letras, numeros);

        /// nos fijamos primero que la patente exista
        num=existeOnoPatenteLetraYNumero(archivoVehiculo, letras);


         if(num==1){ /// si existe ahi si nos fijamos en que posicion esta y la retornamos

            FILE *archi = fopen(archivoVehiculo,"rb");
            stVehiculo a;

                if(archi){

                    while(flag==0 && fread(&a, sizeof(stVehiculo), 1, archi) > 0){

                        char auxPatente[10];
                        strcpy(auxPatente, a.patente.letras);
                        if(strcmpi(letras, auxPatente) == 0){

                        flag=1;
                        }

                    i++;
                    }

                fclose(archi);
                }
        }
        else
        {
            printf("\n\n La patente es incorrecta.\n");
            printf("Presione 's' para intentar de nuevo o cualquier tecla para volver al menu...");
            fflush(stdin);
            scanf("%c", &opcion);
        }

     }while(flag==0 && opcion!='s');

     return i; /// retornamos la pos

    }


/// otra funcion, igual a la anterior
   int retornaPosicionParaModificarVehiculo1(char archivoVehiculo[]){

    char letras[3];
    char numeros[3];
    int num;
    int flag=0;
    int i=0;

    do{
        system("cls");

        printf("\n                    Ingrese las 3 letras de la patente: ");
        fflush(stdin);
        gets(letras);

        printf("\n                    Ingrese los 3 numeros de la patente: ");
        fflush(stdin);
        gets(numeros);

        /// nos fijamos primero que la patente exista
        num=retornaSiPatenteExiste(archivoVehiculo, letras, numeros);

         if(num==1){ /// si existe ahi si nos fijamos en que posicion esta

            FILE *archi = fopen(archivoVehiculo,"rb");
            stVehiculo a;

                if(archi){

                    while(flag==0 && fread(&a, sizeof(stVehiculo), 1, archi) > 0){

                        if((strcmpi(a.patente.letras, letras)==0) && (strcmpi(a.patente.numeros, numeros)==0)){

                        flag=1;
                        }

                    i++;
                    }

                fclose(archi);
                }
        }
        else
        {
            /// si no existe, vuelve a pedirle hasta que el flag deje de ser 0

            printf("\n\n               *** La patente es incorrecta, por favor intente de nuevo ***\n");
            system("pause");
        }

     }while(flag==0);

     return i;

    }

    /// buscamos si existe la patente
    ///devuelve el flag, 1 si existe, 0 sino existe
    int retornaSiPatenteExiste(char archivoVehiculo[], char letras[3], char numeros[3]){

    FILE *archi=fopen(archivoVehiculo, "rb");
    stVehiculo a;
    int flag=0;

    if(archi){

        while(flag==0 && fread(&a, sizeof(stPatente), 1, archi) > 0){

            if((strcmpi(a.patente.letras, letras)==0) && (strcmpi(a.patente.numeros, numeros)==0)){

                flag=1;
            }
        }
        fclose(archi);
    }
    return flag;

    }


    /// MENU USUARIO 2.1
    /// muestra todos los clientes registrados en la plataforma
    /// la funcion de muestra un cliente esta en el apartado de funciones del menu cliente
    void muestraArchivoClientes(char archivo[]){

    FILE *archi = fopen(archivo, "rb");
    stCliente a;

    if(archi){

        while(fread(&a, sizeof(stCliente), 1, archi) > 0){

         muestraUnCliente(a);

        }

        fclose(archi);
    }

    }

    ///MENU USARIO 2.2
    /// ver datos de una persona segun dni
    void muestraUnClienteSegunDNI(char archivoCliente[]){

    FILE *archi=fopen(archivoCliente, "rb");
    stCliente a;
    int dni;
    int flag=0;
    int resultado;

    if(archi){

        do{

            system("cls");

            printf("                         Ingrese el DNI del cliente: ");
            scanf("%d", &dni);

            resultado=saberSiDNIesCliente(archivoCliente, dni); /// depende lo que retorne la funcion, existe o no el cliente

                if(resultado == 1){

                    while(flag==0 && fread(&a, sizeof(stCliente), 1, archi) > 0){

                        if(dni==a.dni){

                            muestraUnCliente(a);
                            flag=1;
                        }
                }
            }
            else{ /// si retorna 0, no existe

                printf("\n el DNI es incorrecto, por favor ingrese uno correcto\n");
                system("pause");
            }


            }while(flag==0);

        fclose(archi);
    }

    }

    /// primero nos fijamos si ese dni existe, retorna el flag
    ///si es 1 si existe, si es 0 no existe
    int saberSiDNIesCliente(char archivoCliente[], int dni){

    FILE *archi =fopen(archivoCliente, "rb");
    stCliente a;
    int flag=0;

    if(archi){

            while(flag==0 && fread(&a, sizeof(stCliente), 1, archi) > 0){

                if(dni == a.dni){

                    flag = 1;
                }
            }

        fclose(archi);
    }
    return flag;
    }


        /// MENU USUARIO 5.1
        ///Modificar alguno de sus datos personales del usuario
        /// buscamos la posicion del usuario en el archivo de usuarios

        void modificarDatosUsuarioAeleccion(char archivo[], int pos)
{
    FILE* archi = fopen(archivo, "r+b");
    stUsuario a;

    if(archi)
    {
        fseek(archi, sizeof(stUsuario)*(pos-1), SEEK_SET);
        fread(&a,sizeof(stUsuario),1,archi);

        a = modificarDatosUsuario(a);

        fseek(archi, sizeof(stUsuario)*(-1), SEEK_CUR);
        fwrite(&a,sizeof(stUsuario),1,archi);

        fclose(archi);
    }
}

        /// aca  elegimos que datos vamos a modificar
        /// menos el dni, que es inmodificable
        stUsuario modificarDatosUsuario(stUsuario a)
{
        printf("\nEstos son sus datos actuales\n");
        muestraUnUsuario(a);

        char nombre = 'n';
        char telefono = 'n';
        char direccion = 'n';

        printf("\nel DNI es un dato inmodificable\n");

        printf("desea cambiar el nombre?(S o N): ");
        fflush(stdin);
        scanf("%c",&nombre);
        if (nombre == 's'){
            printf("Ingrese NUEVO nombre\n");
            fflush(stdin);
            gets(a.nombre);
        }


        printf("\n Desea Modificar el telefono?(S o N) \n");
        fflush(stdin);
        scanf("%c",&telefono);
        if (telefono == 's'){
            printf("Ingrese el NUEVO telefono\n");
            fflush(stdin);
            gets(a.telefono);
        }


        printf("\n Desea Modificar la direccion?(S o N)\n");
        fflush(stdin);
        scanf("%c",&direccion);
        if (direccion == 's'){
            printf("Ingrese la NUEVA direccion\n");
            fflush(stdin);
           gets(a.direccion);
        }

         printf("\n El rol es un dato inmodificable \n");

        printf("\nAsi quedaron modificados los datos\n");
        muestraUnUsuario(a);

return a;
}

/// nos fijamos si el dni es un usuario
/// si esta o no en el archivo usuarios
int saberSiDNIesUsuario(char archivoUsuario[], int dni){

    FILE *archi =fopen(archivoUsuario, "rb");
    stUsuario a;
    int flag=0;

    if(archi){

            while(flag==0 && fread(&a, sizeof(stUsuario), 1, archi) > 0){

                if(dni == a.dni){

                    flag = 1;
                }
            }

        fclose(archi);
    }
    return flag;
    }


    /// una vez cargado los datos modificados, mostramos como quedaron guardados
    void muestraUnUsuario(stUsuario a){

   printf("DNI...........: %d\n", a.dni);
   printf("nombre........: %s\n", a.nombre);
   printf("telefono......: %s\n", a.telefono);
   printf("direccion.....: %s\n", a.direccion);
   printf("rol...........: %s\n", a.rol);
   printf("===================================\n");

    }

    /// aca retornamos en que posicion del archivo se encuentra el dni que nos paso, para luego ser modificado
    int retornaPosicionDNIParaModificarUsuario(char archivo[], int dni){

    int i=0;
    int flag=0;

    FILE *archi = fopen(archivo, "rb");
    stUsuario a;

        if(archi){

            while(flag==0 && fread(&a, sizeof(stUsuario), 1, archi) > 0){

                if(dni==a.dni){

                    flag=1;
                }
                i++;
            }
            fclose(archi);
        }
    return i;
    }


///MENU CLIENTE 1.4 esta funcion deberia estar en el apartado de cliente
/// Vehiculos con disponibilidad, con 5 anios o menos de antiguedad, ordenados por antiguedad.
/// copiamos todo aun arreglo, filtrando si son menores o iguales a 5 años de antiguedad,
/// y despues lo pasamos a un arreglo para ser ordenado

   void pasaArchivoVehiculoToArregloParaSerOrdenadoYmostradoMenores5aniosDisponibles(char archivo[]){

    FILE *archi = fopen(archivo, "rb");
    stVehiculo a;
    int i=0;

    int cantidad = retornaCantidadDeRegistrosArchivo(archivo);

    stVehiculo *b = (stVehiculo *)malloc(sizeof(stVehiculo) * cantidad);

    if(archi){

        while(i<cantidad && fread(&a, sizeof(stVehiculo), 1, archi) > 0){

            if(((2024- a.anio) <= 5) && (a.disponibilidad == 1) )
            {

            b[i]=a;
            i++;

            }
        }
        fclose(archi);
    }

    ordenacionPorSeleccionEstructuraVehiculoPorAnio(b, cantidad); /// ordenamos por anio. esta funcion ya esta creada asi que la reutilizamos
    mostrarEstructuraVehiculo(b, cantidad); /// lo mostramos ya ordenado por anio

    }

    ///MENU USUARIO 4.2
    ///gregar un usuario nuevo.
    /// al ser usuarios, nosotros damos de alta a quien quiera ser usuario tambien
    /// por eso mismo nosotros agregamos a los nuevo

    ///cargamos uno solo y lo retornamos
     stUsuario cargaUnUsuario(){

        stUsuario a;

    printf("\n               Ingrese el DNI: ");
    scanf("%d", &a.dni);

    printf("                 Ingrese el nombre y apellido: ");
    fflush(stdin);
    gets(a.nombre);

    printf("                 Ingrese el telefono: ");
    fflush(stdin);
    gets(a.telefono);

    printf("                 Ingrese el direccion: ");
    fflush(stdin);
    gets(a.direccion);

    printf("                 El rol es usuario.\n");
     strcpy(a.rol, "Usuario"); /// el rol ya esa elegido dependiendo quien se este creando la cuenta

    return a;
    }


    /// pasamos el usuario ya cargado de la funcion anterior al archivo
    ///solamente se carga uno solo
    /// si deseas cargar mas, tiene que volver al menu de opciones y poner cargar un usuario otra vez
    void archivoCargarDatoUsuario(char archivoPersona[], char archivoCuenta[]){

    FILE *archi = fopen(archivoPersona, "ab");
    FILE *archi1 = fopen(archivoCuenta, "ab");
    stUsuario a;
    stAccederCuentaUsuario b;

    if(archi){

        if(archi1){

            a = cargaUnUsuario(); /// pedimos datos personales
            fwrite(&a, sizeof(stUsuario), 1 , archi);

            b = crearCuentaUsuario(); /// pedimos datos de logueo para poder loguearse a futuro
            fwrite(&b, sizeof(stAccederCuentaUsuario), 1, archi1);

        fclose(archi1);
        }
    fclose(archi);
    }
}

    /// pedimos los datos de logueo, contraseña y dni
    stAccederCuentaUsuario crearCuentaUsuario(){

    stAccederCuentaUsuario a;

    printf("\ningrese el DNI, nuevamente, para crear un usuario: ");
    scanf("%d", &a.dni);

    printf("\n ingrese una contrasenia: ");
    fflush(stdin);
    gets(a.contrasenia);

    return a;

    }

    /// mostramos todos los usuarios disponibles
    /// esta funcion no creo que se use en el menu, es simplemente para ver que todo se haya cargado bien
    void muestraArchivoUsuarios(char archivoUsuario[]){

    FILE *archi=fopen(archivoUsuario, "rb");
    stUsuario a;

    if(archi){

        while(fread(&a, sizeof(stUsuario), 1, archi) > 0){

            muestraUnUsuario(a);
        }
    fclose(archi);
    }

    }


/// MENU USUARIO 3.1
///Mostrar una tabla con fecha de inicio y patente de todos los alquileres.


/// muestra solo uno
void mostrarTabla(stAlquiler alquileres)
{
    printf("\n_________________\n");
    printf("\nFecha de inicio: | %i | %i | %i |",alquileres.fechaInicio.dia, alquileres.fechaInicio.mes, alquileres.fechaInicio.anio);
    printf("\nPatente........: | %s |",alquileres.vehiculo.letras);
    printf("\n_________________\n");
}
/// muestra todo el archivo, utilizando la funcion anterior
void mostrarTablaAlquileres(char archivoAlquileres[])
{
    stAlquiler alquiler;

    FILE *archi = fopen(archivoAlquileres, "rb");
    if (archi == NULL)
    {
        system("cls");
        printf("\n| Error al abrir el archivo Alquileres... |\n");
    }
    else
    {
        while (fread(&alquiler, sizeof(stAlquiler),1, archi) > 0)
        {
                 mostrarTabla(alquiler);
        }
        fclose(archi);
    }
}



/// MENU USUARIO 3.2
///Mostrar todos los datos de un alquiler dado su fecha de inicio y patente.

void mostrarDatosAlquilerPorFechaDeInicioYpatente(char archivoAlquileres[])
{
    char control='s';
    int dia=0;
    int mes=0;
    int anio=0;
    char letrasPatente[10];
    char numerosPatente[10];
    int flag=0;
    int pos=0;
    do
    {
    cargarFechaInicioYpatente(&dia,&mes,&anio,letrasPatente,numerosPatente);
    FILE *archi;
    archi = fopen(archivoAlquileres,"rb");
    if(archi == NULL)
    {
        printf("\nError al abrir el archivo\n");
    }
    else
    {
        stAlquiler alquiler;
        while(fread(&alquiler,sizeof(stAlquiler),1,archi) > 0 && flag==0)
        {
            if((dia==alquiler.fechaInicio.dia) && (mes==alquiler.fechaInicio.mes) && (anio==alquiler.fechaInicio.anio) && (strcmpi(letrasPatente,alquiler.vehiculo.letras)==0))
            {
                flag=1;
            }
            pos++;
        }

            if(flag==1)
            {
                system("cls");
                printf("\nDatos Encontrados...  \n");
                fseek(archi, sizeof(stAlquiler)*(pos-1),SEEK_SET);
                fread(&alquiler,sizeof(stAlquiler),1,archi);
                mostrarDatosAlquiler(alquiler);

            }else{

            system("cls");
            printf("\nDatos no encontrados... \n");
        }
        fclose(archi);
    }
    printf("\nDesea continuar buscando (s/n): ");
    fflush(stdin);
    scanf("%c",&control);
    }while(control=='s');
}

/// cargamos las fechas de inicio y patente
void cargarFechaInicioYpatente(int *dia,int *mes,int *anio,char letrasPatente[],char numerosPatente[])
{
    system("cls");
    printf("\nIngrese el dia de inicio: ");
    scanf("%d", dia);
    printf("\nIngrese el mes de inicio: ");
    scanf("%d", mes);
    printf("\nIngrese el anio de inicio: ");
    scanf("%d", anio);

    printf("\nIngrese las letras de la Patente: ");
    fflush(stdin);
    gets(letrasPatente);
    printf("\nIngrese los numeros de la Patente: ");
    fflush(stdin);
    gets(numerosPatente);

    strcat(letrasPatente, numerosPatente);
}

/// mostramos los datos de un alquiler

void mostrarDatosAlquiler(stAlquiler alquiler)
{
    printf("\n===================================================\n");
    printf("Dni............: %i \n",alquiler.dniCliente);
    printf("Patente........: %s \n",alquiler.vehiculo.letras);
    printf("Fecha Inicio...:|%i|%i|%i|\n",alquiler.fechaInicio.dia,alquiler.fechaInicio.mes,alquiler.fechaInicio.anio);
    printf("Hasta..........:|%i|%i|%i|\n",alquiler.fechaFin.dia,alquiler.fechaFin.mes,alquiler.fechaFin.anio);
    printf("Precio total...: $%.2f\n",alquiler.precioTotal);
    printf("Estado.........: %s",alquiler.estado);
    printf("\n===================================================\n");
}



/// MENU USUARIO 3.3
///Sumar los importes de todos los alquileres en el mes y anio especificados.

    void sumaAlquileresPorMesAnio(char archivoAlquileres[], int mes, int anio) {

    FILE *archivo = fopen(archivoAlquileres, "rb");

     float totalAlquileresMes = 0; /// Variable para almacenar la suma total de alquileres del mes objetivo

    if (archivo) {

        stAlquiler alquilerActual; /// Estructura para almacenar el alquiler actual

        while (fread(&alquilerActual, sizeof(stAlquiler), 1, archivo) > 0) {

            if (alquilerActual.fechaInicio.mes == mes && alquilerActual.fechaInicio.anio == anio) {

                totalAlquileresMes = totalAlquileresMes + alquilerActual.precioTotal;
            }
        }

        fclose(archivo);
    }
        if (totalAlquileresMes == 0) {

            printf("\nno se encontraron alquileres en estas fechas\n");
        }
        else{

             printf("\nla suma es de: %2.f", totalAlquileresMes);
        }
    }


/// MENU USUARIO 3.4
/// Buscar y mostrar el alquiler con el precio total mas alto

void buscaYmuestraAlquilerPrecioTotalMasAlto(char archivoAlquileres[]) {
    FILE *archivo = fopen(archivoAlquileres, "rb"); /// Abrir el archivo en modo lectura

    if (archivo) {
        stAlquiler actual;
        stAlquiler masAlto = {0};
        int cantidadLeidos = 0;

        while (fread(&actual, sizeof(stAlquiler), 1, archivo) > 0) {
            if (actual.precioTotal > masAlto.precioTotal) {
                masAlto = actual;
            }
            cantidadLeidos++;
        }

        if (cantidadLeidos > 0) {
            printf("Alquiler de precio total mas alto:\n");

            mostrarDatosAlquiler(masAlto);
        } else {
            printf("No se encontraron alquileres en el archivo.\n");
        }

        fclose(archivo);
    } else {
        printf("Error al abrir el archivo.\n");
    }
}

/// MENU USUARIO 3.5
///Mostrar una tabla con todos los alquileres realizados por un cliente dado su dni (además retorna la cantidad).

void muestraAlquileresSegunDni(char archivoAlquileres[]){

   FILE *archi=fopen(archivoAlquileres, "rb");
    stAlquiler a;
    int dni;
    int i=0;
    int resultado;


    if(archi){
        system("cls");
        printf("\nIngrese su numero de dni: ");
        scanf("%d", &dni);
        /// nos fiamos si existe el DNI del cliente
        resultado=saberSiDniExisteEnAlquileres(archivoAlquileres, dni);

        ///printf("resultado: %d", resultado);

        if(resultado==1){
            while(fread(&a,sizeof(stAlquiler),1,archi)>0){

                if(dni==a.dniCliente){

                    mostrarDatosAlquiler(a);
                    i++;
                }
            }
        }
     fclose(archi);
    }
    else{

    printf("no se abrio");

    }

  printf("\n\n la cantidad de alquileres realizados es: %d", i);
}


/// retorna si existe o no el dni, antes de hacer el alquiler
int saberSiDniExisteEnAlquileres (char archivoAlquileres[], int dni){

    FILE * archi=fopen(archivoAlquileres, "rb");
    stAlquiler a;
    int flag=0;

    if(archi){
        while(flag==0 && fread(&a, sizeof(stAlquiler),1,archi)>0){
            if(dni==a.dniCliente){
                flag=1;
            }
        }
        fclose(archi);
    }
    return flag;
}

/// muestra alquiler segun el dni
void mostraAlquileresSegunDni(char archivoAlquileres[]){

    stAlquiler a;
    int dni;
    int i=0;
    int resultado;
    int flag=0;

    do{
        system("cls");
        printf("\nIngrese el numero de DNI: ");
        scanf("%d", &dni);
        /// nos fiamos si existe el DNI del cliente
        resultado=saberSiDniExisteEnAlquileres(archivoAlquileres, dni);

        if(resultado==1){

             FILE *archi=fopen(archivoAlquileres, "rb");

                 if(archi){

                    while(fread(&a,sizeof(stAlquiler),1,archi)>0){

                        if(dni==a.dniCliente){

                            mostrarDatosAlquiler(a);
                            i++;
                        }
                    }
                    fclose(archi);
                }
                printf("\n la cantidad de alquileres es de: %d", i);
                flag=1;
        }
        else{

            printf("\nel DNI no existe, intentelo nuevamente\n");
            system("pause");
        }

    }while(flag==0);
}

///MENU USUARIO 5.2
/// muestra un dni, en este caso el de la persona que se logueo
  void muestraUnUsuarioConDNI(char archivoUsuario[], int dni){

    FILE *archi=fopen(archivoUsuario, "rb");
    stUsuario a;
    int flag=0;

    if(archi){

        while(flag==0 && fread(&a, sizeof(stUsuario), 1, archi) > 0){

            if(dni==a.dni){

                muestraUnUsuario(a);
                flag=1;
            }
        }

        fclose(archi);
    }

    }

///MENU USUARIO 2.3
/// borrar un cliente

void borrarCliente()
{
    system("cls");
    int dniClienteAeliminar=0;
    int flag=0;
    char opcion;
    printf("|          Eliminar Cliente         | \n\n");
    printf("| Ingrese el DNI del Cliente:  ");
    scanf("%d",&dniClienteAeliminar);
    flag = existeOnoDniCliente(ARCHIVO_CLIENTES,dniClienteAeliminar);/// recorre el archivo "Clientes" verificando si existe.
    if( flag == 1)
    {
        printf("\n| Cliente encontrado...  \n");
        printf("| Esta seguro que desea eliminarlo? s/n ");
        fflush(stdin);
        scanf("%c",&opcion);
        if(opcion == 's')
        {
            eliminarClienteCreandoUnArchivoTemporal(ARCHIVO_CLIENTES,dniClienteAeliminar);
            eliminarCuentaCliente(ARCHIVO_CUENTA_CLIENTES,dniClienteAeliminar);
        }
    }else
    {
        printf("\n| Numero de Dni no encontrado |\n");
    }

}
/// nos fijamos si exsite el cliente
int existeOnoDniCliente(char archivo[],int dni)
{
    int flag=0; /// flag = 0 si no lo encuentra / 1 si lo encuentra.
    stCliente cliente;
    FILE *archi = fopen(archivo,"rb");
    if(archi)
    {
        while(fread(&cliente,sizeof(stCliente),1,archi) > 0)
        {
            if(dni == cliente.dni)
            {
                flag=1;
            }
        }
        fclose(archi);
    }
    else
    {
        printf("\n| ERROR al abrir el archivo |\n");
    }
    return flag;
}

void eliminarClienteCreandoUnArchivoTemporal(char archivo[], int dni)
{
    FILE *archiViejo = fopen(archivo,"rb");                      /// ARCHIVO ACTUAL DE CLIENTES
    FILE *archiNuevo = fopen(ARCHIVO_TEMPORAL_CLIENTES,"ab");    /// ARCHIVO TEMPORAL DE CLIENTES

    if(archiViejo && archiNuevo)    /// SI SE LOGRAN ABRIR LOS ARCHIVOS
    {
        stCliente cliente;
        while(fread(&cliente,sizeof(stCliente),1,archiViejo) > 0)
        {
            if(dni != cliente.dni)
            {
                fwrite(&cliente,sizeof(stCliente),1,archiNuevo);   /// MIENTRAS LEA EL ARCHIVO DE CLIENTES Y EL DNI INGRESADO SEA
            }                                                      /// DIFERENTE AL Q LEA, QUE SE ESCRIBA EN EL ARCHIVO TEMPORAL.
        }
        fclose(archiNuevo);
        fclose(archiViejo);
                                                /// UNA VEZ TERMINADO SE CIERRAN AMBOS ARCHIVOS, SE BORRA EL ARCHIVO VIEJO DE CLIENTES (REMOVE)
        remove(ARCHIVO_CLIENTES);               /// Y EL ARCHIVO TEMPORAL ES RENOMBRADO POR EL NOMBRE DE ARCHIVO CLIENTES...
        rename(ARCHIVO_TEMPORAL_CLIENTES,ARCHIVO_CLIENTES);
    }
}
void eliminarCuentaCliente(char archivoCuentas[],int dni)
{

    FILE *archiCuentas = fopen(archivoCuentas,"rb");    /// ARCHIVO CON CUENTAS CLIENTES (ACTUAL) ///
    FILE *archiTempCuentas = fopen(ARCHIVO_CUENTAS_CLIEN_TEMPORAL,"ab"); /// ARCHIVO TEMPORAL CUENTAS ///

    if(archiCuentas && archiTempCuentas)
    {
        stAccederCuentaCliente cuentas;
        while(fread(&cuentas,sizeof(stAccederCuentaCliente),1,archiCuentas) > 0)
        {
            if(dni != cuentas.dni)                                     /// SI SE LOGRA ABRIR LOS ARCHIVOS, MIENTRAS LEA EL ARCHIVO ACTUAL Y EL DNI
            {                                                           /// SEA DIFERENTE AL INGRESADO, SE PASAN LOS REGISTROS DE TODAS LAS CUENTAS
                fwrite(&cuentas,sizeof(stAccederCuentaCliente),1,archiTempCuentas);  /// DEL ARCHIVO.
            }
        }
        fclose(archiCuentas);
        fclose(archiTempCuentas);
                                                            /// UNA VEZ ACABADO SE CIERRAN AMBOS ARCHIVOS Y SE ELIMINA EL ARCHIVO CON LOS
        remove(ARCHIVO_CUENTA_CLIENTES);                              /// REGISTROS VIEJOS, Y EL ARCHIVO TEMPORAL ES RENOMBRADO POR "ARCHIVO_CUENTA_CLIENTES"
        rename(ARCHIVO_CUENTAS_CLIEN_TEMPORAL,ARCHIVO_CUENTA_CLIENTES);
    }
}

///MENU USUARIO 4.3
/// Borrar un usuario

void borrarUsuario()
{
    system("cls");
    int dniUsuarioAeliminar=0;
    int flag=0;
    char opcion;
    printf("|          Eliminar Usuario         | \n\n");
    printf("| Ingrese el DNI del Usuario:  ");
    scanf("%d",&dniUsuarioAeliminar);
    flag = existeOnoDniUsuario(ARCHIVO_USUARIOS,dniUsuarioAeliminar);/// recorre el archivo "Clientes" verificando si existe.
    if( flag == 1)
    {
        printf("\n| Usuario encontrado...  \n");
        printf("| Esta seguro que desea eliminarlo? s/n ");
        fflush(stdin);
        scanf("%c",&opcion);
        if(opcion == 's')
        {
            eliminarUsuarioCreandoUnArchivoTemporal(ARCHIVO_USUARIOS,dniUsuarioAeliminar);
            eliminarCuentaUsuario(ARCHIVO_CUENTA_USUARIOS,dniUsuarioAeliminar);
        }
    }else
    {
        printf("\n| Numero de Dni no encontrado |\n");
    }

}
/// nos fijamos si existe el usuario
int existeOnoDniUsuario(char archivo[],int dni)
{
    int flag=0; /// flag = 0 si no lo encuentra / 1 si lo encuentra.
    stUsuario usuario;
    FILE *archi = fopen(archivo,"rb");
    if(archi)
    {
        while(fread(&usuario,sizeof(stUsuario),1,archi) > 0)
        {
            if(dni == usuario.dni)
            {
                flag=1;
            }
        }
        fclose(archi);
    }
    else
    {
        printf("\n| ERROR al abrir el archivo |\n");
    }
    return flag;
}

void eliminarUsuarioCreandoUnArchivoTemporal(char archivo[], int dni)
{
    FILE *archiViejo = fopen(archivo,"rb");                      /// ARCHIVO ACTUAL DE CUSUARIOS
    FILE *archiNuevo = fopen(ARCHIVO_TEMPORAL_USUARIOS,"ab");    /// ARCHIVO TEMPORAL DE USUARIOS

    if(archiViejo && archiNuevo)    /// SI SE LOGRAN ABRIR LOS ARCHIVOS
    {
        stUsuario usuario;
        while(fread(&usuario,sizeof(stUsuario),1,archiViejo) > 0)
        {
            if(dni != usuario.dni)
            {
                fwrite(&usuario,sizeof(stUsuario),1,archiNuevo);   /// MIENTRAS LEA EL ARCHIVO DE USUARIOS Y EL DNI INGRESADO SEA
            }                                                      /// DIFERENTE AL Q LEA, QUE SE ESCRIBA EN EL ARCHIVO TEMPORAL.
        }
        fclose(archiNuevo);
        fclose(archiViejo);
                                                /// UNA VEZ TERMINADO SE CIERRAN AMBOS ARCHIVOS, SE BORRA EL ARCHIVO VIEJO DE USUARIOS (REMOVE)
        remove(ARCHIVO_USUARIOS);               /// Y EL ARCHIVO TEMPORAL ES RENOMBRADO POR EL NOMBRE DE ARCHIVO USUARIOS...
        rename(ARCHIVO_TEMPORAL_USUARIOS,ARCHIVO_USUARIOS);
    }
}

void eliminarCuentaUsuario(char archivoCuentas[],int dni)
{

    FILE *archiCuentas = fopen(archivoCuentas,"rb");    /// ARCHIVO CON CUENTAS CLIENTES (ACTUAL) ///
    FILE *archiTempCuentas = fopen(ARCHIVO_CUENTAS_USUA_TEMPORAL,"ab"); /// ARCHIVO TEMPORAL CUENTAS ///

    if(archiCuentas && archiTempCuentas)
    {
        stAccederCuentaUsuario cuentas;
        while(fread(&cuentas,sizeof(stAccederCuentaUsuario),1,archiCuentas) > 0)
        {
            if(dni != cuentas.dni)                                     /// SI SE LOGRA ABRIR LOS ARCHIVOS, MIENTRAS LEA EL ARCHIVO ACTUAL Y EL DNI
            {
                                  /// SEA DIFERENTE AL INGRESADO, SE PASAN LOS REGISTROS DE TODAS LAS CUENTAS
                fwrite(&cuentas,sizeof(stAccederCuentaUsuario),1,archiTempCuentas);  /// DEL ARCHIVO.
            }
        }
        fclose(archiCuentas);
        fclose(archiTempCuentas);
                                                            /// UNA VEZ ACABADO SE CIERRAN AMBOS ARCHIVOS Y SE ELIMINA EL ARCHIVO CON LOS
        remove(ARCHIVO_CUENTA_USUARIOS);                               /// REGISTROS VIEJOS, Y EL ARCHIVO TEMPORAL ES RENOMBRADO POR "ARCHIVO_CUENTA_CLIENTES"
        rename(ARCHIVO_CUENTAS_USUA_TEMPORAL,ARCHIVO_CUENTA_USUARIOS);
    }
}
