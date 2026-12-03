#include <iostream>
#include <unordered_map>
#include <ctime>
#include <cstdlib>

class URLShortener {
    struct URLInfo {
        std::string originalURL;
        time_t expirationTime; // Store expiration as a timestamp
    };

    std::unordered_map<std::string, URLInfo> urlMap;

public:
    // Function to shorten the URL with a TTL (time to live)
    std::string shortenURL(const std::string& originalURL, int ttl) {
        std::string shortURL = generateShortURL(); // Generate a random shortened URL
        time_t currentTime = std::time(nullptr);
        urlMap[shortURL] = {originalURL, currentTime + ttl}; // Store the URL with its expiration time
        return shortURL;
    }

    // Function to retrieve the original URL from the shortened URL
    std::string getOriginalURL(const std::string& shortURL) {
        time_t currentTime = std::time(nullptr);
        if (urlMap.find(shortURL) != urlMap.end()) {
            if (currentTime <= urlMap[shortURL].expirationTime) {
                return urlMap[shortURL].originalURL; // Return the original URL if not expired
            } else {
                urlMap.erase(shortURL); // Remove expired URL
                return "Error: URL expired!";
            }
        }
        return "Error: URL not found!";
    }

private:
    // Function to generate a random 6-character short URL
    std::string generateShortURL() {
        std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
        std::string shortURL;
        for (int i = 0; i < 6; ++i) {
            shortURL += chars[rand() % chars.size()];
        }
        return shortURL;
    }
};

void displayMenu() {
    std::cout << "\n--- URL Shortener Menu ---\n";
    std::cout << "1. Shorten a URL\n";
    std::cout << "2. Access a shortened URL\n";
    std::cout << "3. Exit\n";
    std::cout << "--------------------------\n";
    std::cout << "Enter your choice: ";
}

int main() {
    URLShortener shortener;
    int choice;
    std::string originalURL, shortURL;
    int ttl;

    while (true) {
        displayMenu(); // Display the menu
        
        std::cin >> choice; // Get user choice

        if (choice == 1) {
            std::cout << "Enter the original URL: ";
            std::cin >> originalURL;
            std::cout << "Enter time to live (TTL) in seconds: ";
            std::cin >> ttl;
            
            shortURL = shortener.shortenURL(originalURL, ttl); // Shorten the URL
            std::cout << "Shortened URL: " << shortURL << "\n"; // Display the shortened URL
        } 
        else if (choice == 2) {
            std::cout << "Enter the shortened URL: ";
            std::cin >> shortURL;
            
            std::string original = shortener.getOriginalURL(shortURL); // Retrieve the original URL
            std::cout << original << "\n"; // Display result (original URL or error)
        } 
        else if (choice == 3) {
            std::cout << "Exiting the program.\n";
            break; // Exit the program
        } 
        else {
            std::cout << "Invalid choice, please try again.\n";
        }
    }

    return 0;
}
