#include "autenticacao.hpp"

Autenticador::Autenticador() {}
bool Autenticador::verificarLogin() const { return false; }
//bool Autenticador::realizarLogin(const std::string& email, const std::string& senha, std::vector<Usuario>& usuarios) { return false; }
void Autenticador::logout() {}
Usuario* Autenticador::getUsuarioLogado() { return nullptr; }