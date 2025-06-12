#ifndef UTILS_HPP
#define UTILS_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this file is to define utils functions that dont fit into a class or are used all over the project
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include <string>

namespace Utils
{
/// @brief converts a letter to the corresponding trait as a string
/// @param letter the letter that should be a trait string
/// @return the trait as a string
std::string getFullTraitName(std::string letter);
} // namespace Utils

#endif // !UTILS_HPP
