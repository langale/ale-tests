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

#define CHECK_VALUE_LITERAL_NODE(N, type, actual_value)                        \
	const auto value_optional_m = N->get_value();                              \
	CHECK(value_optional_m);                                                   \
                                                                               \
	const auto& value_any_m = *value_optional_m;                               \
	CHECK(ale::detail::is_type<type>(value_any_m));                            \
	CHECK_EQ(std::any_cast<type>(value_any_m), actual_value)

#define CHECK_CHILD(N, type, value)                                            \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal);                        \
	auto literal_m = dynamic_unique_cast<ale::ast::LiteralNode>(std::move(N)); \
	CHECK_NE(literal_m, nullptr);                                              \
	CHECK_VALUE_LITERAL_NODE(literal_m, type, value);

#define CHECK_CHILDREN(expression, type, values)                               \
	CHECK_NE(expression, nullptr);                                             \
	CHECK_EQ(expression->get_num_children(), values.size());                   \
	auto& expr_children = expression->get_children();                          \
	for (size_t i = 0; i < expr_children.size(); ++i) {                        \
		auto& n_m = expr_children.at(i);                                       \
		CHECK_CHILD(n_m, type, values.at(i));                                  \
	}

#define CHECK_ADDITION(n, values)                                              \
	CHECK_NE(n, nullptr);                                                      \
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Addition);            \
	auto summation_m =                                                         \
		dynamic_unique_cast<ale::ast::ArithmeticAdditionNode>(std::move(n));   \
	CHECK_NE(summation_m, nullptr);                                            \
	CHECK_EQ(summation_m->get_num_children(), values.size());                  \
	CHECK_CHILDREN(summation_m, uint64_t, values);

#define CHECK_SUBTRACTION(n, values)                                           \
	CHECK_NE(n, nullptr);                                                      \
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Subtraction);         \
	auto subtraction_m =                                                       \
		dynamic_unique_cast<ale::ast::ArithmeticSubtractionNode>(              \
			std::move(n)                                                       \
		);                                                                     \
	CHECK_NE(subtraction_m, nullptr);                                          \
	CHECK_EQ(subtraction_m->get_num_children(), values.size());                \
	CHECK_CHILDREN(subtraction_m, uint64_t, values);

#define CHECK_MULTIPLICATION(n, values)                                        \
	CHECK_NE(n, nullptr);                                                      \
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Multiplication);      \
	auto multiplication_m =                                                    \
		dynamic_unique_cast<ale::ast::ArithmeticMultiplicationNode>(           \
			std::move(n)                                                       \
		);                                                                     \
	CHECK_NE(multiplication_m, nullptr);                                       \
	CHECK_EQ(multiplication_m->get_num_children(), values.size());             \
	CHECK_CHILDREN(multiplication_m, uint64_t, values);

#define CHECK_DIVISION(n, values)                                              \
	CHECK_NE(n, nullptr);                                                      \
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Division);            \
	auto division_m =                                                          \
		dynamic_unique_cast<ale::ast::ArithmeticDivisionNode>(std::move(n));   \
	CHECK_NE(division_m, nullptr);                                             \
	CHECK_EQ(division_m->get_num_children(), values.size());                   \
	CHECK_CHILDREN(division_m, uint64_t, values);

#define CHECK_EXPONENTIATION(n, values)                                        \
	CHECK_NE(n, nullptr);                                                      \
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Exponentiation);      \
	auto exponentiation_m =                                                    \
		dynamic_unique_cast<ale::ast::ArithmeticExponentiationNode>(           \
			std::move(n)                                                       \
		);                                                                     \
	CHECK_NE(exponentiation_m, nullptr);                                       \
	CHECK_EQ(exponentiation_m->get_num_children(), values.size());             \
	CHECK_CHILDREN(exponentiation_m, uint64_t, values);

#define CHECK_MODULUS(n, values)                                               \
	CHECK_NE(n, nullptr);                                                      \
	CHECK_EQ(n->get_node_type(), node_type_e::Arithmetic_Modulus);             \
	auto modulus_m =                                                           \
		dynamic_unique_cast<ale::ast::ArithmeticModulusNode>(std::move(n));    \
	CHECK_NE(modulus_m, nullptr);                                              \
	CHECK_EQ(modulus_m->get_num_children(), values.size());                    \
	CHECK_CHILDREN(modulus_m, uint64_t, values);
