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

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>

#define CHECK_TRUE_NODE(N)                                                     \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_True);                   \
	const auto true_m = DYNAMIC_CAST(ale::ast::TrueNode, N);                   \
	CHECK_NE(true_m, nullptr);

#define CHECK_FALSE_NODE(N)                                                    \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_False);                  \
	const auto false_m = DYNAMIC_CAST(ale::ast::FalseNode, N);                 \
	CHECK_NE(false_m, nullptr);

#define CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(N, actual_value)             \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_Unsigned_Integer);       \
	const auto literal_m =                                                     \
		dynamic_cast<const ale::ast::LiteralUnsignedIntegerNode * const>(      \
			N.get()                                                            \
		);                                                                     \
	CHECK_NE(literal_m, nullptr);                                              \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_VALUE_SIGNED_INTEGER_LITERAL_NODE(N, actual_value)               \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_Signed_Integer);         \
	const auto literal_m =                                                     \
		dynamic_cast<const ale::ast::LiteralSignedIntegerNode * const>(        \
			N.get()                                                            \
		);                                                                     \
	CHECK_NE(literal_m, nullptr);                                              \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_VALUE_DECIMAL_LITERAL_NODE(N, actual_value)                      \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_Decimal);                \
	const auto literal_m =                                                     \
		dynamic_cast<const ale::ast::LiteralDecimalNode * const>(N.get());     \
	CHECK_NE(literal_m, nullptr);                                              \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_BOOLEAN_LITERAL_NODE(N, actual_value)                            \
	CHECK_NE(N, nullptr);                                                      \
	const bool check_m = (N->get_node_type() == node_type_e::Literal_True) or  \
						 (N->get_node_type() == node_type_e::Literal_False);   \
	CHECK(check_m);                                                            \
	if (not check_m) {                                                         \
		CHECK(false);                                                          \
	}                                                                          \
	else {                                                                     \
		if (actual_value) {                                                    \
			CHECK_EQ(N->get_node_type(), node_type_e::Literal_True);           \
			const auto true_m = DYNAMIC_CAST(ale::ast::TrueNode, N);           \
			CHECK_NE(true_m, nullptr);                                         \
		}                                                                      \
		else {                                                                 \
			CHECK_EQ(N->get_node_type(), node_type_e::Literal_False);          \
			const auto false_m = DYNAMIC_CAST(ale::ast::FalseNode, N);         \
			CHECK_NE(false_m, nullptr);                                        \
		}                                                                      \
	}

#define CHECK_CHILD_NODE(N, type, actual_value)                                \
	if (type == bool_type) {                                                   \
		CHECK_BOOLEAN_LITERAL_NODE(N, actual_value);                           \
	}                                                                          \
	else if (type == double_type) {                                            \
		CHECK_VALUE_DECIMAL_LITERAL_NODE(N, actual_value);                     \
	}                                                                          \
	else if (type == int_type) {                                               \
		CHECK_VALUE_SIGNED_INTEGER_LITERAL_NODE(N, actual_value);              \
	}                                                                          \
	else if (type == uint_type) {                                              \
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(N, actual_value);            \
	}                                                                          \
	else {                                                                     \
		CHECK(false);                                                          \
	}

#define CHECK_UNARY_NODE(N, node_type, type, actual_value)                     \
	auto unary_m = DYNAMIC_CAST(node_type, N);                                 \
	CHECK_NE(unary_m, nullptr);                                                \
	const auto& literal_node_m = unary_m->get_child();                         \
	CHECK_CHILD_NODE(literal_node_m, type, actual_value);

#define CHECK_CHILDREN(expression, types, values)                              \
	CHECK_EQ(types.size(), values.size());                                     \
	CHECK_NE(expression, nullptr);                                             \
	CHECK_EQ(expression->get_num_children(), values.size());                   \
	CHECK_EQ(expression->get_num_children(), types.size());                    \
	const auto& expr_children = expression->get_children();                    \
	for (size_t i = 0; i < expr_children.size(); ++i) {                        \
		const auto& n_m = expr_children.at(i);                                 \
		const auto& t_m = types.at(i);                                         \
		const auto& v_m = values.at(i);                                        \
		CHECK_CHILD_NODE(n_m, t_m, v_m);                                       \
	}

#define CHECK_CHILDREN_NARY_NODE(                                              \
	N, node_type_enum_value, node_type, types, values                          \
)                                                                              \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_enum_value);                        \
	auto n_ary_m = DYNAMIC_CAST(node_type, N);                                 \
	CHECK_NE(n_ary_m, nullptr);                                                \
	CHECK_EQ(n_ary_m->get_num_children(), values.size());                      \
	CHECK_CHILDREN(n_ary_m, types, values);

#define CHECK_OR(n, types, values)                                             \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n, node_type_e::Logical_Or, ale::ast::LogicalOrNode, types, values     \
	)

#define CHECK_AND(n, types, values)                                            \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n, node_type_e::Logical_And, ale::ast::LogicalAndNode, types, values   \
	)

#define CHECK_COMPARISON_LT(n, types, values)                                  \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Less_Than,                                     \
		ale::ast::ComparisonLessThanNode,                                      \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_COMPARISON_LE(n, types, values)                                  \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Less_Equal,                                    \
		ale::ast::ComparisonLessEqualNode,                                     \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_COMPARISON_GT(n, types, values)                                  \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Greater_Than,                                  \
		ale::ast::ComparisonGreaterThanNode,                                   \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_COMPARISON_GE(n, types, values)                                  \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Greater_Equal,                                 \
		ale::ast::ComparisonGreaterEqualNode,                                  \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_COMPARISON_EQ(n, types, values)                                  \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Equal,                                         \
		ale::ast::ComparisonEqualNode,                                         \
		types,                                                                 \
		values                                                                 \
	)

#define CHECK_COMPARISON_NE(n, types, values)                                  \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Not_Equal,                                     \
		ale::ast::ComparisonNotEqualNode,                                      \
		types,                                                                 \
		values                                                                 \
	)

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
