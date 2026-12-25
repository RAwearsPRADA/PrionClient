module;

#include <string>

export module Validator;



export struct ValidatorResponse {
	bool success;
	std::string field;
	std::string error;
	std::string reason;
};

export class Validator {
private:
	Validator() = default;
	bool isDigit(char c) const {
		return c >= '0' && c <= '9';
	}
	bool isSpecialChar(char c) const {
		return (c >= '!' && c <= '/') ||
			(c >= ':' && c <= '@') ||
			(c >= '[' && c <= '`') ||
			(c >= '{' && c <= '~');
	}

public:
	Validator(const Validator&) = delete;
	Validator& operator=(const Validator&) = delete;

	static Validator& get() {
		static Validator instance;
		return instance;
	}

	ValidatorResponse validateSignupData(std::string login, std::string password) {
		bool hasNumber = false;
		bool hasSpecialChar = false;

		if (login.length() < 3) {
			return ValidatorResponse{ false, "login", "длина логина минимум 3 символа", "length" };
		}
		if (password.length() < 6) {
			return ValidatorResponse{ false, "password", "пароль должен длинее 5 символов", "length" };
		}
		for (char c : password) {
			if (isDigit(c)) {
				hasNumber = true;
			}
			if (isSpecialChar(c)) {
				hasSpecialChar = true;
			}
			if (hasNumber && hasSpecialChar)
				break;
		}
		if (!hasNumber) {
			return ValidatorResponse{ false, "password", "в пароле должна быть хотя бы одна цифра", "number" };
		}
		if (!hasSpecialChar) {
			return ValidatorResponse{ false, "password", "в пароле должен быть хотя бы один спец знак", "special_char" };
		}
		return ValidatorResponse{ true, "", "" };
	}

	bool hasSpecialChar(std::string password) {
		for (char c : password) {
			if (isSpecialChar(c))
				return true;
		}
		return false;
	}
};