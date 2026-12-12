#include "AuthStorage.h"
#include <fstream>
#include <filesystem>
#include <cstdlib>

namespace fs = std::filesystem;

static fs::path GetTokenPath() {
	char* appdata = nullptr;
	size_t length = 0;
	_dupenv_s(&appdata, &length, "APPDATA");
	fs::path dir = fs::path(appdata ? appdata : ".") / "Prion";
	free(appdata);

	fs::create_directories(dir);
	return dir / "token.dat";

}

void SaveToken(const std::string& token) {
	std::ofstream file(GetTokenPath(), std::ios::binary);
	file << token;
}

std::string LoadToken() {
	std::ifstream file(GetTokenPath(), std::ios::binary);
	std::string token;
	if (file.is_open()) {
		std::getline(file, token);
	}
	return token;
}

void ClearToken() {
	fs::remove(GetTokenPath());
}