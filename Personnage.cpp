#include "Personnage.h"

using namespace std;

// Constructeur
Personnage::Personnage(int id, const string& nom) {
    this->id = id;
    this->nom = nom;
    age = nullopt;
    taille = nullopt;
}

// ==================== GETTERS ====================

int Personnage::getId() const {
    return id;
}

const string& Personnage::getNom() const {
    return nom;
}

optional<int> Personnage::getAge() const {
    return age;
}

optional<double> Personnage::getTaille() const {
    return taille;
}

const string& Personnage::getRole() const {
    return role;
}

const string& Personnage::getDescription() const {
    return description;
}

const vector<string>& Personnage::getCapacites() const {
    return capacites;
}

const string& Personnage::getImage() const {
    return image;
}

// ==================== SETTERS ====================

void Personnage::setId(int id) {
    this->id = id;
}

void Personnage::setNom(const string& nom) {
    this->nom = nom;
}

void Personnage::setAge(optional<int> age) {
    this->age = age;
}

void Personnage::setTaille(optional<double> taille) {
    this->taille = taille;
}

void Personnage::setRole(const string& role) {
    this->role = role;
}

void Personnage::setDescription(const string& description) {
    this->description = description;
}

void Personnage::setCapacites(const vector<string>& capacites) {
    this->capacites = capacites;
}

void Personnage::setImage(const string& image) {
    this->image = image;
}