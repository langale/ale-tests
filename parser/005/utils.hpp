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

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>

#define CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(N, actual_value)             \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_Unsigned_Integer);       \
	DYNAMIC_CAST(literal_m, ale::ast::LiteralUnsignedIntegerNode, N);          \
	CHECK_NE(literal_m, nullptr);                                              \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_VALUE_SIGNED_INTEGER_LITERAL_NODE(N, actual_value)               \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_Signed_Integer);         \
	DYNAMIC_CAST(literal_m, ale::ast::LiteralSignedIntegerNode, N);            \
	CHECK_NE(literal_m, nullptr);                                              \
	CHECK_EQ(literal_m->get_value(), actual_value);

#define CHECK_VALUE_DECIMAL_LITERAL_NODE(N, actual_value)                      \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal_Decimal);                \
	DYNAMIC_CAST(literal_m, ale::ast::LiteralDecimalNode, N);                  \
	CHECK_NE(literal_m, nullptr);                                              \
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

#define CHECK_VARIABLE_NODE(N, var_name)                                       \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Variable);                       \
	DYNAMIC_CAST(variable_m, ale::ast::VariableNode, N);                       \
	CHECK_NE(variable_m, nullptr);                                             \
	CHECK_EQ(variable_m->get_variable_name(), var_name);

#define CHECK_SUBSCRIPTED_VARIABLE_NODE(N, var_name, num_children)             \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Subscripted_Variable);           \
	DYNAMIC_CAST(variable_m, ale::ast::SubscriptedVariableNode, N);            \
	CHECK_NE(variable_m, nullptr);                                             \
	CHECK_EQ(variable_m->get_variable_name(), var_name);                       \
	CHECK_EQ(variable_m->get_num_children(), num_children);

#define CHECK_CHILD_NODE(N, type, actual_value, num_children)                  \
	if (type == var_type) {                                                    \
		CHECK_VARIABLE_NODE(N, actual_value);                                  \
	}                                                                          \
	else if (type == subvar_type) {                                            \
		CHECK_SUBSCRIPTED_VARIABLE_NODE(N, actual_value, num_children);        \
	}                                                                          \
	else {                                                                     \
		CHECK(false);                                                          \
	}

#define CHECK_CHILDREN(expression, types, values, children)                    \
	CHECK_EQ(types.size(), values.size());                                     \
	CHECK_NE(expression, nullptr);                                             \
	CHECK_EQ(expression->get_num_children(), values.size());                   \
	CHECK_EQ(expression->get_num_children(), types.size());                    \
	const auto& expr_children = expression->get_children();                    \
	for (size_t i = 0; i < expr_children.size(); ++i) {                        \
		const auto& n_m = expr_children.at(i);                                 \
		const auto& t_m = types.at(i);                                         \
		const auto& v_m = values.at(i);                                        \
		const auto& c_m = children.at(i);                                      \
		CHECK_CHILD_NODE(n_m, t_m, v_m, c_m);                                  \
	}

#define CHECK_VARIABLE_SEQUENCE_NODE(N, lvar_name, rvar_name)                  \
	{                                                                          \
		CHECK_NE(N->get_left_child(), nullptr);                                \
		CHECK_EQ(                                                              \
			N->get_left_child()->get_node_type(),                              \
			node_type_e::Subscripted_Variable                                  \
		);                                                                     \
		DYNAMIC_CAST(                                                          \
			varleft_m, ale::ast::SubscriptedVariableNode, N->get_left_child()  \
		);                                                                     \
		CHECK_EQ(varleft_m->get_variable_name(), lvar_name);                   \
	}                                                                          \
	{                                                                          \
		CHECK_NE(N->get_right_child(), nullptr);                               \
		CHECK_EQ(                                                              \
			N->get_right_child()->get_node_type(),                             \
			node_type_e::Subscripted_Variable                                  \
		);                                                                     \
		DYNAMIC_CAST(                                                          \
			varright_m,                                                        \
			ale::ast::SubscriptedVariableNode,                                 \
			N->get_right_child()                                               \
		);                                                                     \
		CHECK_EQ(varright_m->get_variable_name(), rvar_name);                  \
	}
