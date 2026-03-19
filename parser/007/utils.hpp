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

#include <string_view>
#include <variant>
#include <cstdint>
#include <vector>
#include <string>

#include <tests/utils.hpp>
#include <tests/parser/utils.hpp>

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>

struct VarSeq {
	std::string_view left_var;
	std::vector<int64_t> left_idxs;
	std::string_view right_var;
	std::vector<int64_t> right_idxs;
	node_type_e operator_type;
	bool is_op_null;
};

[[nodiscard]] inline VarSeq make_varseq(
	const std::string_view left_var,
	std::vector<int64_t>&& left_idxs,
	const std::string_view right_var,
	std::vector<int64_t>&& right_idxs,
	const node_type_e op_type,
	const bool is_op_null
)
{
	return VarSeq{
		.left_var = left_var,
		.left_idxs = std::move(left_idxs),
		.right_var = right_var,
		.right_idxs = std::move(right_idxs),
		.operator_type = op_type,
		.is_op_null = is_op_null
	};
}

using Val =
	std::variant<std::string_view, double, int64_t, uint64_t, bool, VarSeq>;
using ValVec = std::vector<Val>;

#define CHECK_VARIABLE_NODE(N, var_name)                                       \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Variable);                     \
	DYNAMIC_CAST(variable_m, ale::ast::VariableNode, N);                       \
	CHECK_EQ(variable_m->get_variable_name(), var_name);

#define CHECK_SUBSCRIPTED_VARIABLE_NODE(N, var_name, num_children)             \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Subscripted_Variable);         \
	DYNAMIC_CAST(variable_m, ale::ast::SubscriptedVariableNode, N);            \
	CHECK_EQ(variable_m->get_variable_name(), var_name);                       \
	CHECK_EQ(variable_m->get_num_children(), num_children);

#define CHECK_VARIABLE_SEQUENCE_NODE_1(N, value_varseq)                        \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Sequence);                     \
	DYNAMIC_CAST(varseq1_m, ale::ast::SequenceNode, N);                        \
	{                                                                          \
		const auto& left_m = varseq1_m->get_left_child();                      \
		REQUIRE_EQ(                                                            \
			left_m->get_node_type(), node_type_e::Subscripted_Variable         \
		);                                                                     \
		DYNAMIC_CAST(left_var_m, ale::ast::SubscriptedVariableNode, left_m);   \
		CHECK_EQ(left_var_m->get_variable_name(), value_varseq.left_var);      \
		CHECK_EQ(                                                              \
			left_var_m->get_num_children(), value_varseq.left_idxs.size()      \
		);                                                                     \
	}                                                                          \
	{                                                                          \
		const auto op = varseq1_m->get_operator_type();                        \
		if (value_varseq.is_op_null) {                                         \
			CHECK(not op.has_value());                                         \
		}                                                                      \
		else {                                                                 \
			CHECK(op.has_value());                                             \
			CHECK_EQ(*op, value_varseq.operator_type);                         \
		}                                                                      \
	}                                                                          \
	{                                                                          \
		const auto& right_m = varseq1_m->get_right_child();                    \
		CHECK_EQ(right_m->get_node_type(), node_type_e::Subscripted_Variable); \
		DYNAMIC_CAST(right_var_m, ale::ast::SubscriptedVariableNode, right_m); \
		CHECK_EQ(right_var_m->get_variable_name(), value_varseq.right_var);    \
		CHECK_EQ(                                                              \
			right_var_m->get_num_children(), value_varseq.right_idxs.size()    \
		);                                                                     \
	}

#define CHECK_VARIABLE_SEQUENCE_NODE_2(N, left_seq, parent_seq, right_seq)     \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Sequence);                     \
	DYNAMIC_CAST(varseq2_m, ale::ast::SequenceNode, N);                        \
	{                                                                          \
		const auto& left_node_m = varseq2_m->get_left_child();                 \
		CHECK_VARIABLE_SEQUENCE_NODE_1(left_node_m, left_seq);                 \
	}                                                                          \
	{                                                                          \
		const auto op_m = varseq2_m->get_operator_type();                      \
		if (parent_seq.is_op_null) {                                           \
			CHECK(not op_m.has_value());                                       \
		}                                                                      \
		else {                                                                 \
			CHECK(op.has_value());                                             \
			CHECK_EQ(*op, parent_seq.operator_type);                           \
		}                                                                      \
	}                                                                          \
	{                                                                          \
		const auto& right_node_m = varseq2_m->get_right_child();               \
		CHECK_VARIABLE_SEQUENCE_NODE_1(right_node_m, right_seq);               \
	}

#define CHECK_TRUE_NODE(N)                                                     \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_True);                 \
	DYNAMIC_CAST(true_m, ale::ast::TrueNode, N);                               \
	REQUIRE_NE(true_m, nullptr);

#define CHECK_FALSE_NODE(N)                                                    \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_False);                \
	DYNAMIC_CAST(false_m, ale::ast::FalseNode, N);                             \
	REQUIRE_NE(false_m, nullptr);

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

#define CHECK_BOOLEAN_LITERAL_NODE(N, actual_value)                            \
	REQUIRE_NE(N, nullptr);                                                    \
	const bool check_m = (N->get_node_type() == node_type_e::Literal_True) or  \
						 (N->get_node_type() == node_type_e::Literal_False);   \
	CHECK(check_m);                                                            \
	if (actual_value) {                                                        \
		REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_True);             \
		DYNAMIC_CAST(true_m, ale::ast::TrueNode, N);                           \
		REQUIRE_NE(true_m, nullptr);                                           \
	}                                                                          \
	else {                                                                     \
		REQUIRE_EQ(N->get_node_type(), node_type_e::Literal_False);            \
		DYNAMIC_CAST(false_m, ale::ast::FalseNode, N);                         \
		REQUIRE_NE(false_m, nullptr);                                          \
	}

#define CHECK_CHILD_NODE(N, type, variant_value, num_children)                 \
	if (type == bool_type) {                                                   \
		CHECK(std::holds_alternative<bool>(variant_value));                    \
		const auto actual_value_m = std::get<bool>(variant_value);             \
		CHECK_BOOLEAN_LITERAL_NODE(N, actual_value_m);                         \
	}                                                                          \
	else if (type == double_type) {                                            \
		CHECK(std::holds_alternative<double>(variant_value));                  \
		const auto actual_value_m = std::get<double>(variant_value);           \
		CHECK_VALUE_DECIMAL_LITERAL_NODE(N, actual_value_m);                   \
	}                                                                          \
	else if (type == int_type) {                                               \
		CHECK(std::holds_alternative<int64_t>(variant_value));                 \
		const auto actual_value_m = std::get<int64_t>(variant_value);          \
		CHECK_VALUE_SIGNED_INTEGER_LITERAL_NODE(N, actual_value_m);            \
	}                                                                          \
	else if (type == uint_type) {                                              \
		CHECK(std::holds_alternative<uint64_t>(variant_value));                \
		const auto actual_value_m = std::get<uint64_t>(variant_value);         \
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(N, actual_value_m);          \
	}                                                                          \
	else if (type == var_type) {                                               \
		CHECK(std::holds_alternative<std::string_view>(variant_value));        \
		const auto actual_value_m = std::get<std::string_view>(variant_value); \
		CHECK_VARIABLE_NODE(N, actual_value_m);                                \
	}                                                                          \
	else if (type == subvar_type) {                                            \
		CHECK(std::holds_alternative<std::string_view>(variant_value));        \
		const auto actual_value_m = std::get<std::string_view>(variant_value); \
		CHECK_SUBSCRIPTED_VARIABLE_NODE(N, actual_value_m, num_children);      \
	}                                                                          \
	else if (type == varseq_type) {                                            \
		CHECK(std::holds_alternative<VarSeq>(variant_value));                  \
		const auto actual_value_m = std::get<VarSeq>(variant_value);           \
		CHECK_VARIABLE_SEQUENCE_NODE_1(N, actual_value_m);                     \
	}                                                                          \
	else {                                                                     \
		CHECK(false);                                                          \
	}

#define CHECK_UNARY_NODE(N, node_type, type, variant_value, num_children)      \
	DYNAMIC_CAST(unary_m, node_type, N);                                       \
	REQUIRE_NE(unary_m, nullptr);                                              \
	const auto& literal_node_m = unary_m->get_child();                         \
	CHECK_CHILD_NODE(literal_node_m, type, variant_value, num_children);

#define CHECK_CHILDREN(N, types, values, children_size)                        \
	CHECK_EQ(types.size(), values.size());                                     \
	REQUIRE_NE(N, nullptr);                                                    \
	CHECK_EQ(N->get_num_children(), values.size());                            \
	CHECK_EQ(N->get_num_children(), types.size());                             \
	const auto& expr_children = N->get_children();                             \
	for (size_t i = 0; i < expr_children.size(); ++i) {                        \
		const auto& n_m = expr_children.at(i);                                 \
		const auto& t_m = types.at(i);                                         \
		const auto& v_m = values.at(i);                                        \
		const auto& c_m = children_size.at(i);                                 \
		CHECK_CHILD_NODE(n_m, t_m, v_m, c_m);                                  \
	}

#define CHECK_CHILDREN_NARY_NODE(                                              \
	N, node_type_enum_value, node_type, types, values, num_children            \
)                                                                              \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_node_type(), node_type_enum_value);                      \
	DYNAMIC_CAST(n_ary_m, node_type, N);                                       \
	REQUIRE_NE(n_ary_m, nullptr);                                              \
	CHECK_EQ(n_ary_m->get_num_children(), values.size());                      \
	CHECK_CHILDREN(n_ary_m, types, values, num_children);

#define CHECK_OR(n, types, values, num_children)                               \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Logical_Or,                                               \
		ale::ast::LogicalOrNode,                                               \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_AND(n, types, values, num_children)                              \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Logical_And,                                              \
		ale::ast::LogicalAndNode,                                              \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_COMPARISON_LT(n, types, values, num_children)                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Less_Than,                                     \
		ale::ast::ComparisonLessThanNode,                                      \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_COMPARISON_LE(n, types, values, num_children)                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Less_Equal,                                    \
		ale::ast::ComparisonLessEqualNode,                                     \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_COMPARISON_GT(n, types, values, num_children)                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Greater_Than,                                  \
		ale::ast::ComparisonGreaterThanNode,                                   \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_COMPARISON_GE(n, types, values, num_children)                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Greater_Equal,                                 \
		ale::ast::ComparisonGreaterEqualNode,                                  \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_COMPARISON_EQ(n, types, values, num_children)                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Equal,                                         \
		ale::ast::ComparisonEqualNode,                                         \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_COMPARISON_NE(n, types, values, num_children)                    \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Comparison_Not_Equal,                                     \
		ale::ast::ComparisonNotEqualNode,                                      \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_ADDITION(n, types, values, num_children)                         \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Addition,                                      \
		ale::ast::ArithmeticAdditionNode,                                      \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_SUBTRACTION(n, types, values, num_children)                      \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Subtraction,                                   \
		ale::ast::ArithmeticSubtractionNode,                                   \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_MULTIPLICATION(n, types, values, num_children)                   \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Multiplication,                                \
		ale::ast::ArithmeticMultiplicationNode,                                \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_DIVISION(n, types, values, num_children)                         \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Division,                                      \
		ale::ast::ArithmeticDivisionNode,                                      \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_EXPONENTIATION(n, types, values, num_children)                   \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Exponentiation,                                \
		ale::ast::ArithmeticExponentiationNode,                                \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)

#define CHECK_MODULUS(n, types, values, num_children)                          \
	CHECK_CHILDREN_NARY_NODE(                                                  \
		n,                                                                     \
		node_type_e::Arithmetic_Modulus,                                       \
		ale::ast::ArithmeticModulusNode,                                       \
		types,                                                                 \
		values,                                                                \
		num_children                                                           \
	)
