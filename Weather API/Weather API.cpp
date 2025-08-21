#include <iostream>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;

int main() {
    std::string city = "";
    
    bool metric = true;
    int metricansw = 0;
    char showsys = ' ';


    std::cout << "Enter name of city :" << std::endl;
    std::getline(std::cin, city);

    std::cout << "Do you want to use metric system : 1.Yes 2.No" << std::endl;
    std::cin >> metricansw;
    std::cin.ignore();

    if (metricansw == 2) { metric = false; }

    std::string api_key = "1363b35538b68a1524ea8e91b9f0fac4";
    std::string url = "";

    if (metric == true) {
        url = "https://api.openweathermap.org/data/2.5/weather?q=" + city + "&appid=" + api_key + "&units=metric&lang=en";
        showsys = 'c';
    }
    else {
        url = "https://api.openweathermap.org/data/2.5/weather?q=" + city + "&appid=" + api_key + "&units=imperial&lang=en";
        showsys = 'f';
    }

    auto r = cpr::Get(cpr::Url(url));// getting json

    if (r.status_code != 200) {
        std::cerr << "Error :" << r.status_code << std::endl << r.error.message << std::endl;
        return 1;
    }
    try {
        json data = json::parse(r.text);// transforming into data text

        std::string descrb = data["weather"][0]["description"];

        double temp = data["main"]["temp"];

        std::cout << "Weather in :" << city << " : " << descrb << " , " << temp << showsys << std::endl;

        int choice = 0;
        std::cout << std::endl << "Show more info ? : 1.Yes 2.No" << std::endl;
        std::cin >> choice;
        std::cin.ignore();

        double feels_like = data["main"]["feels_like"];
        double pressure = data["main"]["pressure"];

        if (choice == 1) {
            std::cout << "Temperature feels like : " << feels_like << showsys << std::endl << "Atmospheric pressure : " << pressure << std::endl;
        }
    }
    catch (std::exception& e) {
        std::cerr << "json.parse error" << e.what() << std::endl;
    }

    return 0;
}
