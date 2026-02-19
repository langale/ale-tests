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

inline ale::lexer::TokenVector make_composite_expression(
	const ale::lexer::token_type_e primary_1,
	const ale::lexer::token_type_e primary_2,
	const ale::lexer::token_type_e secondary_1_1,
	const ale::lexer::token_type_e secondary_1_2,
	const ale::lexer::token_type_e secondary_2_1,
	const ale::lexer::token_type_e secondary_2_2
)
{
	ale::lexer::TokenVector v;
	v.add_token(ale::lexer::token_type_e::Parenthesis_Left, 1);
	v.add_token("a", ale::lexer::token_type_e::Identifier, 1);
	add_subscript(v, "1", ale::lexer::token_type_e::Literal_Number);
	add_subscript(v, "2", ale::lexer::token_type_e::Literal_Number);
	v.add_token(secondary_1_1, 1);
	v.add_token(ale::lexer::token_type_e::Dotdotdot, 1);
	v.add_token(secondary_1_2, 1);
	v.add_token("a", ale::lexer::token_type_e::Identifier, 1);
	add_subscript(v, "3", ale::lexer::token_type_e::Literal_Number);
	add_subscript(v, "4", ale::lexer::token_type_e::Literal_Number);
	v.add_token(ale::lexer::token_type_e::Parenthesis_Right, 1);
	v.add_token(primary_1, 1);
	v.add_token(ale::lexer::token_type_e::Dotdotdot, 1);
	v.add_token(primary_2, 1);
	v.add_token(ale::lexer::token_type_e::Parenthesis_Left, 1);
	v.add_token("a", ale::lexer::token_type_e::Identifier, 1);
	add_subscript(v, "5", ale::lexer::token_type_e::Literal_Number);
	add_subscript(v, "6", ale::lexer::token_type_e::Literal_Number);
	v.add_token(secondary_2_1, 1);
	v.add_token(ale::lexer::token_type_e::Dotdotdot, 1);
	v.add_token(secondary_2_2, 1);
	v.add_token("a", ale::lexer::token_type_e::Identifier, 1);
	add_subscript(v, "7", ale::lexer::token_type_e::Literal_Number);
	add_subscript(v, "8", ale::lexer::token_type_e::Literal_Number);
	v.add_token(ale::lexer::token_type_e::Parenthesis_Right, 1);
	return v;
}

inline ale::lexer::TokenVector make_composite_expression(
	const ale::lexer::token_type_e primary,
	const ale::lexer::token_type_e secondary_1,
	const ale::lexer::token_type_e secondary_2
)
{
	return make_composite_expression(
		primary, primary, secondary_1, secondary_1, secondary_2, secondary_2
	);
}

#define CHECK_SIMPLE_VARIABLE_SEQUENCE(                                        \
	N, left_type, operator_type, right_type                                    \
)                                                                              \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_left_child()->get_node_type(), left_type);                 \
	CHECK_NE(N->get_operator(), nullptr);                                      \
	CHECK_EQ(N->get_operator()->get_node_type(), operator_type);               \
	CHECK_EQ(N->get_right_child()->get_node_type(), right_type);
