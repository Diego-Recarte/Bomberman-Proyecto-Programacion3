#include "sistemausuarios.h"
#include <algorithm>
#include <cctype>

#include <QDir>
#include <QStandardPaths>

SistemaUsuarios::SistemaUsuarios(){
    const QString carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);
    rutaArchivo = (carpeta + "/archivoUsuario.txt").toStdString();
}

bool SistemaUsuarios::registrar(const std::string& nombre,const std::string& contrasena,std::string& error){
    error.clear();

    if (nombre.empty() || contrasena.empty()) {
        error = "El nombre y la contraseña son obligatorios.";
        return false;
    }//Importante comprobar esto para que no nos rompan el archivo de usuarios
    if (nombre.find('|') != std::string::npos || contrasena.find('|') != std::string::npos) {
        error = "El nombre y la contraseña no pueden contener el carácter '|'.";
        return false;
    }

    auto minusculas = [](std::string texto) {
        std::transform(texto.begin(), texto.end(), texto.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return texto;
    };
    for (int i = 0; i < usuarios.obtenerCantidad(); ++i) {
        if (minusculas(usuarios.obtenerPorIndice(i)->usuario.obtenerNombre()) == minusculas(nombre)) {
            error = "Ese nombre de usuario ya está registrado.";
            return false;
        }
    }
    if (usuarios.buscarPorNombre(nombre) != nullptr) {
        error = "Ese nombre de usuario ya está registrado.";
        return false;
    }

    const bool agregado = usuarios.agregar(nombre,contrasena,1,0);

    if (!agregado) {
        error = "No se pudo crear la cuenta.";
        return false;
    }

    nombreActivo = nombre;
    return true;
}

bool SistemaUsuarios::iniciarSesion(const std::string& nombre,const std::string& contrasena,std::string& error){
    error.clear();

    NodoUsuario* encontrado = usuarios.iniciarSesion(nombre,contrasena);

    if (encontrado == nullptr) {
        error = "Nombre o contraseña incorrectos.";
        return false;
    }

    nombreActivo = encontrado->usuario.obtenerNombre();
    return true;
}

std::string SistemaUsuarios::obtenerNombreActivo() const{
    return nombreActivo;
}
void SistemaUsuarios::cerrarSesion(){
    nombreActivo.clear();
}

bool SistemaUsuarios::borrarCuentaActiva(){
    if (nombreActivo.empty()) {
        return false;
    }

    const bool eliminada = usuarios.eliminar(nombreActivo);

    if (!eliminada) {
        return false;
    }

    cerrarSesion();
    return true;
}


void SistemaUsuarios::cargarUsuariosDesdeArchivo(){
    std::ifstream archivoEntrada(rutaArchivo.c_str());
    usuarios.vaciar();

    if (!archivoEntrada.is_open()){
        return;
    }

    std::string linea;

    while (getline(archivoEntrada, linea)){
        if (linea.empty()){
            continue;
        }

        size_t p1 = linea.find(DELIMITADOR);
        size_t p2 = (p1 == std::string::npos) ?std::string::npos : linea.find(DELIMITADOR, p1 + 1);
        size_t p3 = (p2 == std::string::npos) ? std::string::npos : linea.find(DELIMITADOR, p2 + 1);
        size_t p4 = (p3 == std::string::npos) ? std::string::npos : linea.find(DELIMITADOR, p3 + 1);
        size_t p5 = (p4 == std::string::npos) ? std::string::npos : linea.find(DELIMITADOR, p4 + 1);

        if (p1 == std::string::npos || p2 == std::string::npos ||  p3 == std::string::npos ){
            continue;
        }

        if (p4 != std::string::npos && p5 == std::string::npos){
            continue;
        }

        std::string nombre = linea.substr(0, p1);
        std::string PIN = linea.substr(p1 + 1, p2 - (p1 + 1));
        std::string nivelTexto = linea.substr(p2 + 1, p3 - (p2 + 1));
        std::string trofeosTexto;
        std::string volumenMusicaTexto = "50";
        std::string volumenEfectosTexto = "50";

        if (p4 == std::string::npos){
            trofeosTexto = linea.substr(p3 + 1);
        }
        else{
            trofeosTexto = linea.substr(p3 + 1, p4 - (p3 + 1));
            volumenMusicaTexto = linea.substr(p4 + 1, p5 - (p4 + 1));
            volumenEfectosTexto = linea.substr(p5 + 1);
        }

        int nivel= 0;
        int trofeo=0;
        int volumenMusica = 50;
        int volumenEfectos = 50;

        try{
            nivel = stoi(nivelTexto);
        }
        catch (...){
            continue;
        }

        try{
            trofeo = stoi(trofeosTexto);
        }
        catch (...){
            continue;
        }

        try{
            volumenMusica = stoi(volumenMusicaTexto);
            volumenEfectos = stoi(volumenEfectosTexto);
        }
        catch (...){
            continue;
        }

        usuarios.agregar(nombre,PIN,nivel, trofeo);

        NodoUsuario* nodo = usuarios.buscarPorNombre(nombre);

        if (nodo != nullptr){
            nodo->usuario.establecerVolumenMusica(volumenMusica);
            nodo->usuario.establecerVolumenEfectos(volumenEfectos);
        }
    }

    archivoEntrada.close();
}

void  SistemaUsuarios::guardarUsuariosEnArchivo(){
    std::ofstream archivoSalida(rutaArchivo.c_str(),  std::ios::trunc);

    if (!archivoSalida.is_open()){
        return;
    }

    for (int indice = 0; indice < usuarios.obtenerCantidad(); indice++){archivoSalida << usuarios.obtenerPorIndice(indice)->usuario.obtenerNombre() << DELIMITADOR<< usuarios.obtenerPorIndice(indice)->usuario.obtenerContrasena() << DELIMITADOR<< usuarios.obtenerPorIndice(indice)->usuario.obtenerNivel() << DELIMITADOR<< usuarios.obtenerPorIndice(indice)->usuario.obtenerTrofeos() << DELIMITADOR<< usuarios.obtenerPorIndice(indice)->usuario.obtenerVolumenMusica() << DELIMITADOR<< usuarios.obtenerPorIndice(indice)->usuario.obtenerVolumenEfectos() << "\n";
    }

    archivoSalida.close();
}

ListaUsuarios& SistemaUsuarios:: obtenerLista(){
    return usuarios;
}



Usuario* SistemaUsuarios::obtenerUsuarioActivo(){
    if (nombreActivo.empty()){
        return nullptr;
    }

    NodoUsuario* nodo = usuarios.buscarPorNombre(nombreActivo);

    if (nodo == nullptr){
        return nullptr;
    }

    return &nodo->usuario;
}