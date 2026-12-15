#ifndef DBCONFIG_H
#define DBCONFIG_H

// Zugangsdaten zur SQL-Server-Datenbank.
// ACHTUNG: Diese Datei steht in der .gitignore und wird NICHT committet,
// weil sie ein Passwort enthält. Als Vorlage dient dbconfig.example.h.

namespace DbConfig {
inline constexpr const char *Treiber   = "ODBC Driver 18 for SQL Server";
inline constexpr const char *Server    = "localhost";
inline constexpr const char *Datenbank = "huehnermanager";
inline constexpr const char *Benutzer  = "sa";
inline constexpr const char *Passwort  = "7b%pL>Wg";
}

#endif // DBCONFIG_H
