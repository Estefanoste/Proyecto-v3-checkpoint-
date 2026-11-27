#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;

// Rango permitido para las calificaciones. Si su escala es de 0 a 10,
// solo hay que cambiar CALIF_MAX a 10.
const float CALIF_MIN = 0;
const float CALIF_MAX = 100;

struct Carrera
{
    string nombre;
    string clave;
};

struct Grupo
{
    string nombre;
    int carrera;        // Indice de la carrera dentro del vector carreras
};

struct Maestro
{
    string nombre;
    string materia;
};

struct Alumno
{
    string nombre;
    string matricula;
    float calif[3];
    float promedio;
    int grupo;          // Indice del grupo dentro del vector grupos
};

// FUNCIONES PARA LEER DATOS DEL TECLADO

/*
 * leerNumero
 * Muestra un mensaje y lee un numero del teclado. Si el usuario escribe
 * algo que no es un numero (por ejemplo una letra), vuelve a pedirlo en
 * lugar de entrar en un ciclo infinito.
 * Parametro: mensaje - texto que se muestra al usuario.
 * Regresa: el numero capturado.
 */
float leerNumero(string mensaje)
{
    float valor;

    cout << mensaje;
    while (!(cin >> valor))         // Si la lectura falla (dato invalido)...
    {
        cin.clear();                // ...se limpia el estado de error de cin
        cin.ignore(1000, '\n');     // ...se descarta lo que escribio mal
        cout << "Dato invalido. " << mensaje;
    }
    cin.ignore(1000, '\n');         // Se quita el salto de linea que quedo pendiente
    return valor;
}

/*
 * leerNumeroRango
 * Igual que leerNumero, pero ademas vuelve a pedir el dato hasta que
 * este entre minimo y maximo (incluidos).
 * Parametros: mensaje - texto que se muestra al usuario.
 *             minimo, maximo - limites permitidos.
 * Regresa: el numero capturado, ya dentro del rango.
 */
float leerNumeroRango(string mensaje, float minimo, float maximo)
{
    float valor = leerNumero(mensaje);

    while (valor < minimo || valor > maximo)
    {
        cout << "Debe estar entre " << minimo << " y " << maximo << ". ";
        valor = leerNumero(mensaje);
    }
    return valor;
}

/*
 * leerTextoTeclado
 * Muestra un mensaje y lee una linea completa de texto (con espacios).
 * Parametro: mensaje - texto que se muestra al usuario.
 * Regresa: el texto capturado.
 */
string leerTextoTeclado(string mensaje)
{
    string texto;

    cout << mensaje;
    getline(cin, texto);
    return texto;
}

// FUNCIONES DE APOYO

/*
 * nombreCarreraDeGrupo
 * Obtiene el nombre de la carrera a la que pertenece un grupo, revisando
 * que los dos indices sean validos para no salirse de los vectores.
 * Parametros: indiceGrupo - posicion del grupo en el vector grupos.
 *             grupos, carreras - vectores con los datos.
 * Regresa: el nombre de la carrera, o "(sin carrera)" si algo no es valido.
 */
string nombreCarreraDeGrupo(int indiceGrupo, vector<Grupo>& grupos, vector<Carrera>& carreras)
{
    if (indiceGrupo < 0 || indiceGrupo >= (int)grupos.size())
    {
        return "(sin carrera)";
    }

    int indiceCarrera = grupos[indiceGrupo].carrera;

    if (indiceCarrera < 0 || indiceCarrera >= (int)carreras.size())
    {
        return "(sin carrera)";
    }

    return carreras[indiceCarrera].nombre;
}

/*
 * buscarMatricula
 * Busca un alumno por su matricula.
 * Parametros: alumnos - vector donde se busca.
 *             matricula - matricula a buscar.
 * Regresa: la posicion del alumno, o -1 si no existe.
 */
int buscarMatricula(vector<Alumno>& alumnos, string matricula)
{
    for (int i = 0; i < (int)alumnos.size(); i++)
    {
        if (alumnos[i].matricula == matricula)
        {
            return i;
        }
    }
    return -1;
}

// FUNCIONES PARA LEER DATOS DE datos.txt

/*
 * saltarEtiqueta
 * Avanza en el archivo hasta pasar los dos puntos ":" y el espacio que
 * les sigue. Los titulos y las lineas en blanco (que no tienen ":")
 * tambien se saltan, porque ignore() avanza hasta encontrar el ":".
 * Parametro: archivo - archivo abierto para lectura.
 */
void saltarEtiqueta(ifstream& archivo)
{
    archivo.ignore(1000, ':');      // Descarta todo hasta el ":" (incluido)
    if (archivo.peek() == ' ')      // Si lo siguiente es un espacio...
    {
        archivo.get();              // ...tambien se descarta
    }
}

/*
 * leerTexto
 * Lee un dato de texto del archivo (lo que va despues de "Etiqueta: ").
 * Parametro: archivo - archivo abierto para lectura.
 * Regresa: el texto leido.
 */
string leerTexto(ifstream& archivo)
{
    string texto;

    saltarEtiqueta(archivo);
    getline(archivo, texto);        // Lee el resto de la linea
    return texto;
}

/*
 * leerDato
 * Lee un dato numerico del archivo (lo que va despues de "Etiqueta: ").
 * Se usa tanto para decimales (calificaciones) como para enteros
 * (cantidades, grupo y carrera); para los enteros se convierte con (int).
 * Parametro: archivo - archivo abierto para lectura.
 * Regresa: el numero leido (0 si no pudo leerlo).
 */
float leerDato(ifstream& archivo)
{
    float valor = 0;                // Se inicializa para no devolver basura

    saltarEtiqueta(archivo);
    archivo >> valor;
    archivo.ignore(1000, '\n');     // Descarta el resto de la linea
    return valor;
}

/*
 * guardarDatos
 * Escribe en datos.txt todas las carreras, grupos, maestros y alumnos que
 * estan en memoria. Si el archivo ya existe, se sobrescribe.
 * IMPORTANTE: el orden en que se escribe aqui debe ser el mismo orden en
 * que se lee en cargarDatos.
 * Parametros: alumnos, grupos, maestros, carreras - vectores a guardar.
 */
void guardarDatos(vector<Alumno>& alumnos,
    vector<Grupo>& grupos,
    vector<Maestro>& maestros,
    vector<Carrera>& carreras)
{
    ofstream archivo("datos.txt");

    // Si no se pudo crear el archivo, se avisa y se termina la funcion
    if (!archivo)
    {
        cout << "Error al guardar.\n";
        return;
    }

    archivo << fixed << setprecision(2);    // Las calificaciones se guardan con 2 decimales

    // ----- Seccion de carreras -----
    archivo << "===== CARRERAS =====\n";
    archivo << "Total de carreras: " << carreras.size() << "\n\n";

    for (int i = 0; i < (int)carreras.size(); i++)
    {
        archivo << "Carrera " << i + 1 << "\n"
            << "Nombre: " << carreras[i].nombre << "\n"
            << "Clave: " << carreras[i].clave << "\n\n";
    }

    // ----- Seccion de grupos -----
    archivo << "===== GRUPOS =====\n";
    archivo << "Total de grupos: " << grupos.size() << "\n\n";

    for (int i = 0; i < (int)grupos.size(); i++)
    {
        archivo << "Grupo " << i + 1 << "\n"
            << "Nombre: " << grupos[i].nombre << "\n"
            << "Numero de carrera: " << grupos[i].carrera + 1 << "\n"    // En el archivo empieza en 1
            << "Carrera: " << nombreCarreraDeGrupo(i, grupos, carreras) << "\n\n";
    }

    // ----- Seccion de maestros -----
    archivo << "===== MAESTROS =====\n";
    archivo << "Total de maestros: " << maestros.size() << "\n\n";

    for (int i = 0; i < (int)maestros.size(); i++)
    {
        archivo << "Maestro " << i + 1 << "\n"
            << "Nombre: " << maestros[i].nombre << "\n"
            << "Materia: " << maestros[i].materia << "\n\n";
    }

    // ----- Seccion de alumnos -----
    archivo << "===== ALUMNOS =====\n";
    archivo << "Total de alumnos: " << alumnos.size() << "\n\n";

    for (int i = 0; i < (int)alumnos.size(); i++)
    {
        Alumno& a = alumnos[i];             // Referencia para escribir mas corto

        archivo << "Alumno " << i + 1 << "\n"
            << "Nombre: " << a.nombre << "\n"
            << "Matricula: " << a.matricula << "\n"
            << "Calificacion 1: " << a.calif[0] << "\n"
            << "Calificacion 2: " << a.calif[1] << "\n"
            << "Calificacion 3: " << a.calif[2] << "\n"
            << "Promedio: " << a.promedio << "\n"
            << "Grupo: " << a.grupo + 1 << "\n"      // En el archivo el grupo empieza en 1
            << "Carrera: " << nombreCarreraDeGrupo(a.grupo, grupos, carreras) << "\n\n";
    }

    cout << "\nDatos guardados correctamente.\n";
}

/*
 * cargarDatos
 * Lee datos.txt y llena los vectores con lo que encuentre, reemplazando
 * lo que hubiera en memoria. Si el archivo no existe, no hace nada.
 * Si el archivo esta danado, avisa y deja intactos los datos en memoria.
 * Parametros: alumnos, grupos, maestros, carreras - vectores a llenar.
 */
void cargarDatos(vector<Alumno>& alumnos,
    vector<Grupo>& grupos,
    vector<Maestro>& maestros,
    vector<Carrera>& carreras)
{
    ifstream archivo("datos.txt");

    // Si el archivo no existe, el programa inicia con todo vacio
    if (!archivo)
    {
        cout << "\nNo existe archivo. Iniciando vacio.\n";
        return;
    }

    // Se lee primero a vectores temporales: si el archivo esta danado
    // no se pierden los datos que ya estaban en memoria.
    vector<Carrera> tmpCarreras;
    vector<Grupo> tmpGrupos;
    vector<Maestro> tmpMaestros;
    vector<Alumno> tmpAlumnos;
    int cantidad;

    // Carreras
    cantidad = (int)leerDato(archivo);              // "Total de carreras"
    for (int i = 0; i < cantidad && archivo; i++)   // "&& archivo" corta si hubo error
    {
        Carrera c;
        c.nombre = leerTexto(archivo);
        c.clave = leerTexto(archivo);
        tmpCarreras.push_back(c);
    }

    // Grupos
    cantidad = (int)leerDato(archivo);              // "Total de grupos"
    for (int i = 0; i < cantidad && archivo; i++)
    {
        Grupo g;
        g.nombre = leerTexto(archivo);
        g.carrera = (int)leerDato(archivo) - 1;     // En el archivo empieza en 1; en memoria en 0
        leerTexto(archivo);                         // "Carrera": solo informativa

        // Si la carrera del grupo no existe, el archivo se considera danado
        if (g.carrera < 0 || g.carrera >= (int)tmpCarreras.size())
        {
            archivo.setstate(ios::failbit);
        }

        tmpGrupos.push_back(g);
    }

    // Maestros
    cantidad = (int)leerDato(archivo);              // "Total de maestros"
    for (int i = 0; i < cantidad && archivo; i++)
    {
        Maestro m;
        m.nombre = leerTexto(archivo);
        m.materia = leerTexto(archivo);
        tmpMaestros.push_back(m);
    }

    // Alumnos
    cantidad = (int)leerDato(archivo);              // "Total de alumnos"
    for (int i = 0; i < cantidad && archivo; i++)
    {
        Alumno a;
        a.nombre = leerTexto(archivo);
        a.matricula = leerTexto(archivo);
        a.calif[0] = leerDato(archivo);
        a.calif[1] = leerDato(archivo);
        a.calif[2] = leerDato(archivo);
        leerDato(archivo);                          // "Promedio": solo informativo, se recalcula
        a.grupo = (int)leerDato(archivo) - 1;       // En el archivo empieza en 1; en memoria en 0
        leerTexto(archivo);                         // "Carrera": solo informativa
        a.promedio = (a.calif[0] + a.calif[1] + a.calif[2]) / 3;

        // Si el grupo del alumno no existe, el archivo se considera danado
        if (a.grupo < 0 || a.grupo >= (int)tmpGrupos.size())
        {
            archivo.setstate(ios::failbit);
        }

        tmpAlumnos.push_back(a);
    }

    // Si hubo cualquier error de lectura, no se carga nada
    if (!archivo)
    {
        cout << "\nArchivo vacio o corrompido. No se cargaron datos.\n";
        return;
    }

    // Todo se leyo bien: ahora si se reemplazan los datos en memoria
    carreras = tmpCarreras;
    grupos = tmpGrupos;
    maestros = tmpMaestros;
    alumnos = tmpAlumnos;

    cout << "\nDatos cargados correctamente.\n";
}

// FUNCIONES DE REPORTES

/*
 * mostrarDatos
 * Imprime en la terminal todas las carreras, grupos, maestros y alumnos.
 * Si alguna lista esta vacia, lo indica.
 * Parametros: alumnos, grupos, maestros, carreras - vectores a mostrar.
 */
void mostrarDatos(vector<Alumno>& alumnos,
    vector<Grupo>& grupos,
    vector<Maestro>& maestros,
    vector<Carrera>& carreras)
{
    // ----- Carreras -----
    cout << "\n===== CARRERAS =====\n";
    if (carreras.empty())
    {
        cout << "No hay carreras registradas.\n";
    }
    for (int i = 0; i < (int)carreras.size(); i++)
    {
        cout << i + 1 << ". " << carreras[i].nombre
            << " (" << carreras[i].clave << ")\n";
    }

    // ----- Grupos -----
    cout << "\n===== GRUPOS =====\n";
    if (grupos.empty())
    {
        cout << "No hay grupos registrados.\n";
    }
    for (int i = 0; i < (int)grupos.size(); i++)
    {
        cout << i + 1 << ". " << grupos[i].nombre
            << " - " << nombreCarreraDeGrupo(i, grupos, carreras) << "\n";
    }

    // ----- Maestros -----
    cout << "\n===== MAESTROS =====\n";
    if (maestros.empty())
    {
        cout << "No hay maestros registrados.\n";
    }
    for (int i = 0; i < (int)maestros.size(); i++)
    {
        cout << i + 1 << ". " << maestros[i].nombre
            << " - " << maestros[i].materia << "\n";
    }

    // ----- Alumnos -----
    cout << "\n===== ALUMNOS =====\n";
    if (alumnos.empty())
    {
        cout << "No hay alumnos registrados.\n";
    }
    for (int i = 0; i < (int)alumnos.size(); i++)
    {
        string nombreGrupo = "(sin grupo)";

        if (alumnos[i].grupo >= 0 && alumnos[i].grupo < (int)grupos.size())
        {
            nombreGrupo = grupos[alumnos[i].grupo].nombre;
        }

        cout << "\nNombre: " << alumnos[i].nombre << "\n"
            << "Matricula: " << alumnos[i].matricula << "\n"
            << "Promedio: " << fixed << setprecision(2) << alumnos[i].promedio << "\n"
            << "Grupo: " << nombreGrupo << "\n"
            << "Carrera: " << nombreCarreraDeGrupo(alumnos[i].grupo, grupos, carreras) << "\n";
    }
}

/*
 * generarReporte
 * Crea reporte.txt con los alumnos ordenados por promedio, de mayor a
 * menor, en forma de tabla (numero, nombre, matricula, grupo y promedio).
 * Recibe una COPIA del vector de alumnos para ordenarla sin cambiar el
 * orden original de los datos en memoria.
 * Parametros: alumnos - copia del vector de alumnos.
 *             grupos  - vector de grupos (para mostrar el nombre del grupo).
 */
void generarReporte(vector<Alumno> alumnos, vector<Grupo>& grupos)
{
    // Sin alumnos no hay nada que reportar
    if (alumnos.empty())
    {
        cout << "\nNo hay alumnos para el reporte.\n";
        return;
    }

    ofstream reporte("reporte.txt");

    if (!reporte)
    {
        cout << "Error al generar reporte.\n";
        return;
    }

    // Ordenamiento burbuja de mayor a menor promedio.
    // Solo se intercambia si el siguiente es ESTRICTAMENTE mayor, asi los
    // alumnos con el mismo promedio conservan su orden original.
    for (int i = 0; i < (int)alumnos.size() - 1; i++)
    {
        for (int j = 0; j < (int)alumnos.size() - 1 - i; j++)
        {
            if (alumnos[j + 1].promedio > alumnos[j].promedio)
            {
                Alumno aux = alumnos[j];
                alumnos[j] = alumnos[j + 1];
                alumnos[j + 1] = aux;
            }
        }
    }

    // Encabezado de la tabla. setw(n) reserva n espacios para cada columna
    // y left alinea el texto a la izquierda.
    reporte << "REPORTE DE ALUMNOS (ordenado por promedio, de mayor a menor)\n"
        << string(78, '=') << "\n"
        << left << setw(5) << "#" << setw(24) << "Nombre"
        << setw(12) << "Matricula" << setw(18) << "Grupo" << "Promedio\n"
        << string(78, '-') << "\n";

    // Una fila por alumno
    for (int i = 0; i < (int)alumnos.size(); i++)
    {
        string nombreGrupo = "(sin grupo)";

        if (alumnos[i].grupo >= 0 && alumnos[i].grupo < (int)grupos.size())
        {
            nombreGrupo = grupos[alumnos[i].grupo].nombre;
        }

        // substr(0, n) recorta el texto a n caracteres para que no se
        // desalineen las columnas cuando un dato es muy largo.
        reporte << left << setw(5) << i + 1
            << setw(24) << alumnos[i].nombre.substr(0, 23)
            << setw(12) << alumnos[i].matricula.substr(0, 11)
            << setw(18) << nombreGrupo.substr(0, 17)
            << fixed << setprecision(2) << alumnos[i].promedio << "\n";
    }

    cout << "\nReporte generado correctamente.\n";
}

// El programa principal inicia desde aqui

int main()
{
    int opcion;

    // Los datos del sistema viven en estos cuatro vectores mientras el
    // programa esta abierto. Se guardan en datos.txt con la opcion 6 y
    // tambien automaticamente al salir.
    vector<Alumno> alumnos;
    vector<Grupo> grupos;
    vector<Maestro> maestros;
    vector<Carrera> carreras;

    // Al iniciar se cargan automaticamente los datos guardados existentes
    cargarDatos(alumnos, grupos, maestros, carreras);

    // Ciclo del menu: se repite hasta que el usuario elija salir del sistema
    do
    {
        cout << "\n===== MENU =====\n"
            << "1. Capturar alumnos\n"
            << "2. Capturar grupos\n"
            << "3. Capturar maestros\n"
            << "4. Capturar carreras\n"
            << "5. Mostrar datos\n"
            << "6. Guardar datos\n"
            << "7. Cargar datos\n"
            << "8. Generar reporte\n"
            << "9. Salir\n";

        opcion = (int)leerNumero("Opcion: ");

        switch (opcion)
        {
        // ----- Opcion 1: capturar alumnos -----
        case 1:
        {
            // Un alumno necesita pertenecer a un grupo, asi que debe existir al menos uno
            if (grupos.empty())
            {
                cout << "\nPrimero capture un grupo.\n";
                break;
            }

            int cantidad;

            // Se pide la cantidad hasta que sea mayor a cero
            do
            {
                cantidad = (int)leerNumero("Cantidad de alumnos: ");
            } while (cantidad <= 0);

            for (int i = 0; i < cantidad; i++)
            {
                Alumno a;
                float suma = 0;

                cout << "\nAlumno " << i + 1 << endl;
                a.nombre = leerTextoTeclado("Nombre: ");
                a.matricula = leerTextoTeclado("Matricula: ");

                // No se permiten dos alumnos con la misma matricula
                while (buscarMatricula(alumnos, a.matricula) != -1)
                {
                    cout << "Esa matricula ya existe. ";
                    a.matricula = leerTextoTeclado("Matricula: ");
                }

                // Se capturan las 3 calificaciones (dentro del rango) y se van sumando
                for (int j = 0; j < 3; j++)
                {
                    a.calif[j] = leerNumeroRango("Calificacion " + to_string(j + 1) + ": ",
                        CALIF_MIN, CALIF_MAX);
                    suma += a.calif[j];
                }

                a.promedio = suma / 3;

                // Se muestran los grupos disponibles
                cout << "\nGrupos disponibles:\n";
                for (int k = 0; k < (int)grupos.size(); k++)
                {
                    cout << k + 1 << ". " << grupos[k].nombre
                        << " - " << nombreCarreraDeGrupo(k, grupos, carreras) << endl;
                }

                // Solo se acepta un numero de grupo existente
                int seleccion = (int)leerNumeroRango("Seleccione grupo: ", 1, (float)grupos.size());

                a.grupo = seleccion - 1;    // En memoria el indice empieza en 0
                alumnos.push_back(a);
            }
            break;
        }

        // ----- Opcion 2: capturar un grupo -----
        case 2:
        {
            // Un grupo necesita pertenecer a una carrera, asi que debe existir al menos una
            if (carreras.empty())
            {
                cout << "\nPrimero capture una carrera.\n";
                break;
            }

            Grupo g;
            g.nombre = leerTextoTeclado("Nombre del grupo: ");

            // Se muestran las carreras disponibles
            cout << "\nCarreras disponibles:\n";
            for (int k = 0; k < (int)carreras.size(); k++)
            {
                cout << k + 1 << ". " << carreras[k].nombre
                    << " (" << carreras[k].clave << ")" << endl;
            }

            int seleccion = (int)leerNumeroRango("Seleccione carrera: ", 1, (float)carreras.size());

            g.carrera = seleccion - 1;      // En memoria el indice empieza en 0
            grupos.push_back(g);
            break;
        }

        // ----- Opcion 3: capturar un maestro -----
        case 3:
        {
            Maestro m;
            m.nombre = leerTextoTeclado("Nombre del docente: ");
            m.materia = leerTextoTeclado("Materia: ");
            maestros.push_back(m);
            break;
        }

        // ----- Opcion 4: capturar una carrera -----
        case 4:
        {
            Carrera c;
            c.nombre = leerTextoTeclado("Nombre de la carrera: ");
            c.clave = leerTextoTeclado("Clave de la carrera: ");
            carreras.push_back(c);
            break;
        }

        // ----- Opcion 5: imprimir todos los datos en la terminal -----
        case 5:
            mostrarDatos(alumnos, grupos, maestros, carreras);
            break;

        // ----- Opcion 6: guardar los datos en datos.txt -----
        case 6:
            guardarDatos(alumnos, grupos, maestros, carreras);
            break;

        // ----- Opcion 7: cargar los datos desde datos.txt -----
        case 7:
        {
            // Se confirma porque cargar reemplaza lo que no se haya guardado
            string respuesta = leerTextoTeclado("Se reemplazaran los datos en memoria. Continuar? (s/n): ");

            if (respuesta == "s" || respuesta == "S")
            {
                cargarDatos(alumnos, grupos, maestros, carreras);
            }
            else
            {
                cout << "\nCarga cancelada.\n";
            }
            break;
        }

        // ----- Opcion 8: generar el archivo reporte.txt -----
        case 8:
            generarReporte(alumnos, grupos);
            break;

        // ----- Opcion 9: guardar automaticamente y salir -----
        case 9:
            guardarDatos(alumnos, grupos, maestros, carreras);
            cout << "\nFin del programa.\n";
            break;

        // ----- Cualquier otra opcion -----
        default:
            cout << "\nOpcion invalida.\n";
        }

    } while (opcion != 9);

    return 0;
}
