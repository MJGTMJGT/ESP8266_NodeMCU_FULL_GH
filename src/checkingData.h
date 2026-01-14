


bool isFloat(const String& str) {
    // Проверяем, является ли строка пустой
    if (str.length() == 0) {
        return false;
    }
    // Пробуем преобразовать строку в float
    float value = str.toFloat();
    // Проверяем, если преобразованное значение равно 0
    // Если строка равна "0", это допустимое значение
    if (value == 0) {
        return (str == "0"); // Возвращаем true, если строка "0"
    }
    return true; // Если значение не равно 0, значит, это допустимое число
}

bool isInteger(const String& str) {
    // Проверяем, является ли строка пустой
    if (str.length() == 0) {
        return false;
    }

    // Убираем пробелы в начале и конце строки
    String trimmedStr = str;
    trimmedStr.trim();

    // Проверяем, является ли строка отрицательным числом
    int startIndex = 0;
    if (trimmedStr[0] == '-') {
        startIndex = 1; // Начинаем проверку с 1, чтобы пропустить знак минус
    }

    // Проверяем, что строка состоит только из цифр
    for (unsigned int i = startIndex; i < trimmedStr.length(); i++) {
        if (!isdigit(trimmedStr[i])) {
            return false;
        }
    }

    // Если все проверки пройдены, значит, это допустимое целое число
    return true;
}


// bool isInteger(const String& str) {
//     // Проверяем, является ли строка пустой
//     if (str.length() == 0) {
//         return false;
//     }

//     // Пробуем преобразовать строку в int
//     int value = str.toInt();

//     // Проверяем, если преобразованное значение равно 0
//     // Если строка равна "0", это допустимое значение
//     if (value == 0) {
//         return (str == "0"); // Возвращаем true, если строка "0"
//     }

//     // Проверяем, что строка состоит только из цифр
//     for (unsigned int i = 0; i < str.length(); i++) {
//         if (!isdigit(str[i])) {
//             return false;
//         }
//     }

//     return true; // Если все проверки пройдены, значит, это допустимое целое число
// }


// bool isInteger(const String& str) {
//     // Проверяем, является ли строка пустой
//     if (str.length() == 0) return false;

//     // Проверяем знак
//     size_t start = 0;
//     if (str[0] == '-' || str[0] == '+') {
//         start = 1; // Пропускаем знак
//     }

//     // Проверяем, что все остальные символы - цифры
//     for (size_t i = start; i < str.length(); ++i) {
//         if (!isdigit(str[i])) {
//             return false; // Если найден нецифровой символ, возвращаем false
//         }
//     }

//     return true; // Если все символы - цифры, возвращаем true
// }

