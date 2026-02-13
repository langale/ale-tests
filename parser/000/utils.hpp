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
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_e::Literal);                        \
	const auto literal_m =                                                     \
		dynamic_cast<const ale::ast::LiteralNode * const>(N.get());            \
	CHECK_NE(literal_m, nullptr);                                              \
	const auto& value_any_m = literal_m->get_value();                          \
	CHECK(ale::detail::is_type<type>(value_any_m));                            \
	CHECK_EQ(std::any_cast<type>(value_any_m), actual_value);

#define CHECK_UNARY_NODE(node_type, type, actual_value)                        \
	auto res = ale::parser::parse_arithmetic_expression(v, 0);                 \
	CHECK(ale::parser::result_is_matched_rule(res));                           \
	auto m = std::move(std::get<MatchedRule>(res));                            \
	CHECK_NE(m.node, nullptr);                                                 \
	CHECK_EQ(m.next_token, 2);                                                 \
	const auto& unary = dynamic_cast<node_type *>(m.node.get());               \
	CHECK_NE(unary, nullptr);                                                  \
	const auto& literal_node = unary->get_child();                             \
	CHECK_VALUE_LITERAL_NODE(literal_node, type, actual_value);

#define CHECK_CHILD_IS_LITERAL(N, type, value)                                 \
	const auto& child_m = N->get_child();                                      \
	CHECK_VALUE_LITERAL_NODE(child_m, type, value);

#define CHECK_CHILDREN(expression, type, values)                               \
	CHECK_NE(expression, nullptr);                                             \
	CHECK_EQ(expression->get_num_children(), values.size());                   \
	const auto& expr_children = expression->get_children();                    \
	for (size_t i = 0; i < expr_children.size(); ++i) {                        \
		const auto& n_m = expr_children.at(i);                                 \
		CHECK_VALUE_LITERAL_NODE(n_m, type, values.at(i));                     \
	}

#define CHECK_CHILDREN_NARY_NODE(                                              \
	N, node_type_enum_value, node_type_ast, values                             \
)                                                                              \
	CHECK_NE(N, nullptr);                                                      \
	CHECK_EQ(N->get_node_type(), node_type_enum_value);                        \
	auto n_ary_m = dynamic_cast<const node_type_ast * const>(N.get());         \
	CHECK_NE(n_ary_m, nullptr);                                                \
	CHECK_EQ(n_ary_m->get_num_children(), values.size());                      \
	CHECK_CHILDREN(n_ary_m, uint64_t, values);

#define CHECK_ADDITION(n, values)                                              \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Addition,                                      \
		ale::ast::ArithmeticAdditionNode,                                      \
		values                                                                 \
	)

#define CHECK_SUBTRACTION(n, values)                                           \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Subtraction,                                   \
		ale::ast::ArithmeticSubtractionNode,                                   \
		values                                                                 \
	)

#define CHECK_MULTIPLICATION(n, values)                                        \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Multiplication,                                \
		ale::ast::ArithmeticMultiplicationNode,                                \
		values                                                                 \
	)

#define CHECK_DIVISION(n, values)                                              \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Division,                                      \
		ale::ast::ArithmeticDivisionNode,                                      \
		values                                                                 \
	)

#define CHECK_EXPONENTIATION(n, values)                                        \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Exponentiation,                                \
		ale::ast::ArithmeticExponentiationNode,                                \
		values                                                                 \
	)

#define CHECK_MODULUS(n, values)                                               \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Modulus,                                       \
		ale::ast::ArithmeticModulusNode,                                       \
		values                                                                 \
	)
