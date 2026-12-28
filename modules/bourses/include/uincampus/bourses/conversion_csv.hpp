#pragma once

#include <string>
#include "uincampus/bourses/programme.hpp"

namespace uin::bourses {

bool sauvegarderGestionnaire(const GestionnaireBourses& g, const std::string& dossier);
bool chargerGestionnaire(GestionnaireBourses& g, const std::string& dossier);

} // namespace uin::bourses
