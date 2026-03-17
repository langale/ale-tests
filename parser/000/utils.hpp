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

#include <tests/utils.hpp>
#include <tests/parser/utils.hpp>

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>

#define CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(N, actual_value)             \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_Unsigned_Integer);     \
	DYNAMIC_CAST(literal_m, ale::ast::LiteralUnsignedIntegerNode, N);          \
	REQUIRE_NE(literal_m, nullptr);                                            \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_VALUE_SIGNED_INTEGER_LITERAL_NODE(N, actual_value)               \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_Signed_Integer);       \
	DYNAMIC_CAST(literal_m, ale::ast::LiteralSignedIntegerNode, N);            \
	REQUIRE_NE(literal_m, nullptr);                                            \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_VALUE_DECIMAL_LITERAL_NODE(N, actual_value)                      \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_Decimal);              \
	DYNAMIC_CAST(literal_m, ale::ast::LiteralDecimalNode, N);                  \
	REQUIRE_NE(literal_m, nullptr);                                            \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_NODE_IS_LITERAL(N, type, actual_value)                           \
	if (type == double_type) {                                                 \
		CHECK_VALUE_DECIMAL_LITERAL_NODE(N, actual_value);                     \
	}                                                                          \
	else if (type == int_type) {                                               \
		CHECK_VALUE_SIGNED_INTEGER_LITERAL_NODE(N, actual_value);              \
	}                                                                          \
	else if (type == uint_type) {                                              \
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(N, actual_value);            \
	}

#define CHECK_UNARY_NODE(N, node_type, value_type, actual_value)               \
	DYNAMIC_CAST(unary_m, node_type, N);                                       \
	const auto& child_m = unary_m->get_child();                                \
	CHECK_NODE_IS_LITERAL(child_m, value_type, actual_value);

#define CHECK_CHILDREN(expression, types, values)                              \
	CHECK_EQ(types.size(), values.size());                                     \
	REQUIRE_NE(expression, nullptr);                                           \
	CHECK_EQ(expression->get_num_children(), values.size());                   \
	const auto& expr_children = expression->get_children();                    \
	for (size_t i = 0; i < expr_children.size(); ++i) {                        \
		const auto& node_m = expr_children.at(i);                              \
		const auto& type_m = types.at(i);                                      \
		const auto& value_m = values.at(i);                                    \
		CHECK_NODE_IS_LITERAL(node_m, type_m, value_m);                        \
	}

#define CHECK_CHILDREN_NARY_NODE(                                              \
	N, node_type_enum_value, node_type_ast, types, values                      \
)                                                                              \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_enum_value);                      \
	DYNAMIC_CAST(n_ary_m, node_type_ast, N);                                   \
	REQUIRE_NE(n_ary_m, nullptr);                                              \
	CHECK_EQ(n_ary_m->get_num_children(), values.size());                      \
	CHECK_CHILDREN(n_ary_m, types, values);

#define CHECK_ADDITION(n, types, values)                                       \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Addition,                                      \
		ale::ast::ArithmeticAdditionNode,                                      \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_SUBTRACTION(n, types, values)                                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Subtraction,                                   \
		ale::ast::ArithmeticSubtractionNode,                                   \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_MULTIPLICATION(n, types, values)                                 \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Multiplication,                                \
		ale::ast::ArithmeticMultiplicationNode,                                \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_DIVISION(n, types, values)                                       \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Division,                                      \
		ale::ast::ArithmeticDivisionNode,                                      \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_EXPONENTIATION(n, types, values)                                 \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Exponentiation,                                \
		ale::ast::ArithmeticExponentiationNode,                                \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_MODULUS(n, types, values)                                        \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Modulus,                                       \
		ale::ast::ArithmeticModulusNode,                                       \
		types,                                                                 \
		values                                                                 \
	)
