#include "Usuario.h"
#include "AdministradorDeSesion.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

bool Usuario::IniciarSesion()
{
    AdministradorDeSesion adminSesion;
    int idUsuario = 0;

    cout << "Correo: ";
    cin >> correo;

    cout << "Password: ";
    cin >> password;

    vector<shared_ptr<Usuario>> usuarios = ObtenerUsuarios();

    // Validar credenciales
    for (const auto& usuario : usuarios)
    {
        if (usuario->ValidarInicioSesion(correo, password))
        {
            idUsuario = usuario->getId();
            break;
        }
    }

    // Si no existe, se detiene
    if (idUsuario == 0)
    {
        cout << "\nCredenciales inválidas.\n";
        return false;
    }

    // Registrar sesión
    if (adminSesion.login(correo, password, usuarios))
    {
        cout << "\nInicio de sesión exitoso para: " << correo << "\n";
        return true;
    }

    cout << "\nError al iniciar sesión.\n";
    return false;
}

int Usuario::getId() const
{
    return id;
}

string Usuario::getCorreo() const
{
    return correo;
}

bool Usuario::RegistrarUsuario(string nombre, string correo, string password)
{
    vector<shared_ptr<Usuario>> usuarios = ObtenerUsuarios();

    // Generar ID
    id = usuarios.empty() ? 1 : usuarios.back()->getId() + 1;

    ofstream outputFile("usuarios.txt", ios::app);

    if (!outputFile.is_open())
        return false;

    outputFile << id << " " << nombre << " " << correo << " " << password << endl;
    outputFile.close();

    cout << "Usuario registrado exitosamente." << endl;
    return true;
}

vector<shared_ptr<Usuario>> Usuario::ObtenerUsuarios()
{
    vector<shared_ptr<Usuario>> usuariosReg;
    ifstream inputFile("usuarios.txt");

    if (!inputFile.is_open())
        return usuariosReg;

    string line;
    while (getline(inputFile, line))
    {
        stringstream ss(line);
        vector<string> datos;
        string palabra;

        while (ss >> palabra)
            datos.push_back(palabra);

        if (datos.size() == 4)
        {
            usuariosReg.push_back(make_shared<Usuario>(
                stoi(datos[0]), datos[1], datos[2], datos[3]
            ));
        }
    }

    return usuariosReg;
}

