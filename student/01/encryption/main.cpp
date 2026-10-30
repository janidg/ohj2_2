#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

bool isValidEncryptionKey(const std::string& key) {
    // Tarkistetaan salausavaimen pituus
    if (key.length() != 26) {
        std::cout << "Error! The encryption key must contain 26 characters." << std::endl;
        return false;
    }

    // Tarkistetaan, että avain sisältää vain pienaakkosia
    if (!std::all_of(key.begin(), key.end(), [](char c) { return std::islower(c); })) {
        std::cout << "Error! The encryption key must contain only lower case characters." << std::endl;
        return false;
    }

    // Tarkistetaan, että avain sisältää kaikki aakkoset a-z
    std::vector<bool> alphabet(26, false); // Vektori pitämään kirjaa aakkosten läsnäolosta

    for (char c : key) {
        if (std::islower(c)) {
            alphabet[c - 'a'] = true; // Merkintä kirjaimen indeksissä
        }
    }

    if (std::count(alphabet.begin(), alphabet.end(), true) != 26) {
        std::cout << "Error! The encryption key must contain all alphabets a-z." << std::endl;
        return false;
    }

    return true;
}

std::string encryptText(const std::string& text, const std::string& key) {
    std::string encryptedText;
    for (char c : text) {
        if (std::islower(c)) {
            // Etsitään kirjaimen paikka aakkosissa
            size_t index = c - 'a';
            // Korvataan kirjain salausavaimen vastaavalla kirjaimella
            encryptedText += key[index];
        } else {
            // Kirjainta ei salata, joten jätetään se muuttumattomaksi
            encryptedText += c;
        }
    }
    return encryptedText;
}

int main() {
    std::string key;
    std::cout << "Enter the encryption key: ";
    std::cin >> key;

    // Tarkistetaan salausavain
    if (!isValidEncryptionKey(key)) {
        return EXIT_FAILURE;
    }

    std::string text;
    std::cout << "Enter the text to be encrypted: ";
    std::cin >> text;

    // Tarkistetaan salattava teksti
    if (!std::all_of(text.begin(), text.end(), [](char c) { return std::islower(c); })) {
        std::cout << "Error! The text to be encrypted must contain only lower case characters." << std::endl;
        return EXIT_FAILURE;
    }

    // Salataan teksti
    std::string encryptedText = encryptText(text, key);
    std::cout << "Encrypted text: " << encryptedText << std::endl;

    return 0;

}

