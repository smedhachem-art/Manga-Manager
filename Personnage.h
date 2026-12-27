#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <string>
#include <vector>
#include <optional>

class Personnage {
private:
    int id;
    std::string nom;
    std::optional<int> age;
    std::optional<double> taille;
    std::string role;
    std::string description;
    std::vector<std::string> capacites;
    std::string image;

public:
    // Constructeur
    Personnage(int id = 0, const std::string& nom = "");

    // Getters
    int getId() const;
    const std::string& getNom() const;
    std::optional<int> getAge() const;
    std::optional<double> getTaille() const;
    const std::string& getRole() const;
    const std::string& getDescription() const;
    const std::vector<std::string>& getCapacites() const;
    const std::string& getImage() const;

    // Setters
    void setId(int id);
    void setNom(const std::string& nom);
    void setAge(std::optional<int> age);
    void setTaille(std::optional<double> taille);
    void setRole(const std::string& role);
    void setDescription(const std::string& description);
    void setCapacites(const std::vector<std::string>& capacites);
    void setImage(const std::string& image);
};

#endif