/*********************************************************************
 *
 * Tests for the ALE language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Contact:
 *
 *     Lluís Alemany Puig
 *     lluis.alemany.puig@gmail.com
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#pragma once

#include <ale/lexer/TokenVector.hpp>

inline void add_subscript(
	ale::lexer::TokenVector& v, std::string s, const ale::lexer::token_type_e tt
)
{
	v.add_token(ale::lexer::token_type_e::Underscore, 1);
	v.add_token(ale::lexer::token_type_e::Curly_Bracket_Left, 1);
	v.add_token(std::move(s), tt, 1);
	v.add_token(ale::lexer::token_type_e::Curly_Bracket_Right, 1);
}
