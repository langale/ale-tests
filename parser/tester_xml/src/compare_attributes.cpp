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

#include <expected>
#include <print>

// n-ary nodes
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/ProgramNode.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
// ternary nodes
#include <ale/ast/ternary_nodes/IfElseNode.hpp>
// binary nodes
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/DeclarationNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/binary_nodes/WhileLoopNode.hpp>
// unary nodes
#include <ale/ast/unary_nodes/NegationNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>
// zero ary nodes
#include <ale/ast/zero_ary_nodes/LiteralFalseNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralTrueNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/LiteralStringNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
// function nodes
#include <ale/ast/hybrid_nodes/FunctionNode.hpp>

#include <ale/ast/utils/node_type_to_string.hpp>

#include "parser/tester_xml/src/CompareResult.hpp"
#include "parser/tester_xml/src/utils.hpp"

namespace tester {

#define FORMAT(...)                                                            \
	std::string                                                                \
	{                                                                          \
		std::format(__VA_ARGS__).c_str()                                       \
	}

// N-ary nodes

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ArithmeticAdditionNode&,
	const ale::ast::ArithmeticAdditionNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ArithmeticSubtractionNode&,
	const ale::ast::ArithmeticSubtractionNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ArithmeticMultiplicationNode&,
	const ale::ast::ArithmeticMultiplicationNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ArithmeticDivisionNode&,
	const ale::ast::ArithmeticDivisionNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ArithmeticExponentiationNode&,
	const ale::ast::ArithmeticExponentiationNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ArithmeticModulusNode&,
	const ale::ast::ArithmeticModulusNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ComparisonEqualNode&,
	const ale::ast::ComparisonEqualNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ComparisonNotEqualNode&,
	const ale::ast::ComparisonNotEqualNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ComparisonLessEqualNode&,
	const ale::ast::ComparisonLessEqualNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ComparisonLessThanNode&,
	const ale::ast::ComparisonLessThanNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ComparisonGreaterEqualNode&,
	const ale::ast::ComparisonGreaterEqualNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ComparisonGreaterThanNode&,
	const ale::ast::ComparisonGreaterThanNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::LogicalAndNode&,
	const ale::ast::LogicalAndNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::LogicalOrNode&,
	const ale::ast::LogicalOrNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::SubscopeModifierNode&,
	const ale::ast::SubscopeModifierNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::CommaSeparatedGroupNode&,
	const ale::ast::CommaSeparatedGroupNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::SubscriptedVariableNode& received,
	const ale::ast::SubscriptedVariableNode& expected,
	const std::string_view tab
)
{
	if (received.get_variable_name() != expected.get_variable_name()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in variable name.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, received.get_variable_name()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_variable_name())
		);
	}
	if (received.get_indices_order() != expected.get_indices_order()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in indices order.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, received.get_indices_order()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_indices_order())
		);
	}
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::ProgramNode&,
	const ale::ast::ProgramNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}

// Ternary nodes

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::IfElseNode&,
	const ale::ast::IfElseNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}

// Binary nodes

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::AssignationNode&,
	const ale::ast::AssignationNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::DeclarationNode& received,
	const ale::ast::DeclarationNode& expected,
	const std::string_view tab
)
{
	if (received.get_variable_type() != expected.get_variable_type()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in variable type.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, received.get_variable_type()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_variable_type())
		);
	}
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::SequenceNode& received,
	const ale::ast::SequenceNode& expected,
	const std::string_view tab
)
{
	const auto received_operator_w = received.get_operator_type();
	const auto expected_operator_w = expected.get_operator_type();
	if (received_operator_w.has_value() != expected_operator_w.has_value()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in the existence of operator.\n",
				tab,
				branch
			) +
			FORMAT(
				"{}    Received: {}.\n", tab, received_operator_w.has_value()
			) +
			FORMAT(
				"{}    Expected: {}.\n", tab, expected_operator_w.has_value()
			)
		);
	}
	if (received_operator_w.has_value()) {
		const auto received_operator = *received_operator_w;
		const auto expected_operator = *expected_operator_w;
		if (received_operator != expected_operator) {
			return make_bad_compare_result(
				FORMAT(
					"{}In branch {}, mismatch in operator type.\n", tab, branch
				) +
				FORMAT("{}    Received: {}.\n", tab, received_operator) +
				FORMAT("{}    Expected: {}.\n", tab, expected_operator)
			);
		}
	}
	if (received.get_depth() != expected.get_depth()) {
		return make_bad_compare_result(
			FORMAT("{}In branch {}, mismatch in depth.\n", tab, branch) +
			FORMAT("{}    Received: {}.\n", tab, received.get_depth()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_depth())
		);
	}
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::WhileLoopNode&,
	const ale::ast::WhileLoopNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}

// Unary nodes

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::NegationNode&,
	const ale::ast::NegationNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::NegativeNode&,
	const ale::ast::NegativeNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::PositiveNode&,
	const ale::ast::PositiveNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}

// Zero ary nodes

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::LiteralTrueNode&,
	const ale::ast::LiteralTrueNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}
[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>&,
	const ale::ast::LiteralFalseNode&,
	const ale::ast::LiteralFalseNode&,
	const std::string_view
)
{
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::LiteralSignedIntegerNode& received,
	const ale::ast::LiteralSignedIntegerNode& expected,
	const std::string_view tab
)
{
	if (received.get_value() != expected.get_value()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in operator type.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, received.get_value()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_value())
		);
	}
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::LiteralUnsignedIntegerNode& received,
	const ale::ast::LiteralUnsignedIntegerNode& expected,
	const std::string_view tab
)
{
	if (received.get_value() != expected.get_value()) {
		return make_bad_compare_result(
			FORMAT("{}In branch {}, mismatch in value.\n", tab, branch) +
			FORMAT("{}    Received: {}.\n", tab, received.get_value()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_value())
		);
	}
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::LiteralDecimalNode& received,
	const ale::ast::LiteralDecimalNode& expected,
	const std::string_view tab
)
{
	if (received.get_value() != expected.get_value()) {
		return make_bad_compare_result(
			FORMAT("{}In branch {}, mismatch in value.\n", tab, branch) +
			FORMAT("{}    Received: {}.\n", tab, received.get_value()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_value())
		);
	}
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::LiteralStringNode& received,
	const ale::ast::LiteralStringNode& expected,
	const std::string_view tab
)
{
	if (received.get_value() != expected.get_value()) {
		return make_bad_compare_result(
			FORMAT("{}In branch {}, mismatch in value.\n", tab, branch) +
			FORMAT("{}    Received: {}.\n", tab, received.get_value()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_value())
		);
	}
	return make_good_compare_result(true);
}

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::VariableNode& received,
	const ale::ast::VariableNode& expected,
	const std::string_view tab
)
{
	if (received.get_variable_name() != expected.get_variable_name()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in the variable names.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, received.get_variable_name()) +
			FORMAT("{}    Expected: {}.\n", tab, expected.get_variable_name())
		);
	}
	return make_good_compare_result(true);
}

// Hybrid nodes

[[nodiscard]] CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const ale::ast::FunctionNode& f1,
	const ale::ast::FunctionNode& f2,
	const std::string_view tab
)
{
	if (f1.get_name() != f2.get_name()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in the function names.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, f1.get_name()) +
			FORMAT("{}    Expected: {}.\n", tab, f2.get_name())
		);
	}
	if (f1.get_return_type() != f2.get_return_type()) {
		return make_bad_compare_result(
			FORMAT(
				"{}In branch {}, mismatch in the return type.\n", tab, branch
			) +
			FORMAT("{}    Received: {}.\n", tab, f1.get_return_type()) +
			FORMAT("{}    Expected: {}.\n", tab, f2.get_return_type())
		);
	}
	return true;
}

#define STATIC_CAST(type, n) static_cast<const ale::ast::type *>(n.get())

CompareResult compare_attributes(
	const std::vector<size_t>& branch,
	const std::unique_ptr<ale::ast::Node>& received,
	const std::unique_ptr<ale::ast::Node>& expected,
	const std::string_view tab
) noexcept
{
	const auto t = received->get_node_type();
#if defined DEBUG
	assert(t == expected->get_node_type());
#endif

	switch (t) {
		// n-ary nodes
	case ale::ast::node_type_e::Arithmetic_Addition:
		return compare_attributes(
			branch,
			*STATIC_CAST(ArithmeticAdditionNode, received),
			*STATIC_CAST(ArithmeticAdditionNode, expected),
			tab
		);
	case ale::ast::node_type_e::Arithmetic_Subtraction:
		return compare_attributes(
			branch,
			*STATIC_CAST(ArithmeticSubtractionNode, received),
			*STATIC_CAST(ArithmeticSubtractionNode, expected),
			tab
		);

	case ale::ast::node_type_e::Arithmetic_Multiplication:
		return compare_attributes(
			branch,
			*STATIC_CAST(ArithmeticMultiplicationNode, received),
			*STATIC_CAST(ArithmeticMultiplicationNode, expected),
			tab
		);

	case ale::ast::node_type_e::Arithmetic_Division:
		return compare_attributes(
			branch,
			*STATIC_CAST(ArithmeticDivisionNode, received),
			*STATIC_CAST(ArithmeticDivisionNode, expected),
			tab
		);

	case ale::ast::node_type_e::Arithmetic_Exponentiation:
		return compare_attributes(
			branch,
			*STATIC_CAST(ArithmeticExponentiationNode, received),
			*STATIC_CAST(ArithmeticExponentiationNode, expected),
			tab
		);

	case ale::ast::node_type_e::Arithmetic_Modulus:
		return compare_attributes(
			branch,
			*STATIC_CAST(ArithmeticModulusNode, received),
			*STATIC_CAST(ArithmeticModulusNode, expected),
			tab
		);

	case ale::ast::node_type_e::Comparison_Equal:
		return compare_attributes(
			branch,
			*STATIC_CAST(ComparisonEqualNode, received),
			*STATIC_CAST(ComparisonEqualNode, expected),
			tab
		);

	case ale::ast::node_type_e::Comparison_Not_Equal:
		return compare_attributes(
			branch,
			*STATIC_CAST(ComparisonNotEqualNode, received),
			*STATIC_CAST(ComparisonNotEqualNode, expected),
			tab
		);

	case ale::ast::node_type_e::Comparison_Less_Equal:
		return compare_attributes(
			branch,
			*STATIC_CAST(ComparisonLessEqualNode, received),
			*STATIC_CAST(ComparisonLessEqualNode, expected),
			tab
		);
	case ale::ast::node_type_e::Comparison_Less_Than:
		return compare_attributes(
			branch,
			*STATIC_CAST(ComparisonLessThanNode, received),
			*STATIC_CAST(ComparisonLessThanNode, expected),
			tab
		);
	case ale::ast::node_type_e::Comparison_Greater_Equal:
		return compare_attributes(
			branch,
			*STATIC_CAST(ComparisonGreaterEqualNode, received),
			*STATIC_CAST(ComparisonGreaterEqualNode, expected),
			tab
		);
	case ale::ast::node_type_e::Comparison_Greater_Than:
		return compare_attributes(
			branch,
			*STATIC_CAST(ComparisonGreaterThanNode, received),
			*STATIC_CAST(ComparisonGreaterThanNode, expected),
			tab
		);
	case ale::ast::node_type_e::Logical_And:
		return compare_attributes(
			branch,
			*STATIC_CAST(LogicalAndNode, received),
			*STATIC_CAST(LogicalAndNode, expected),
			tab
		);
	case ale::ast::node_type_e::Logical_Or:
		return compare_attributes(
			branch,
			*STATIC_CAST(LogicalOrNode, received),
			*STATIC_CAST(LogicalOrNode, expected),
			tab
		);
	case ale::ast::node_type_e::Subscope_Modifier:
		return compare_attributes(
			branch,
			*STATIC_CAST(SubscopeModifierNode, received),
			*STATIC_CAST(SubscopeModifierNode, expected),
			tab
		);
	case ale::ast::node_type_e::Comma_Separated_Group:
		return compare_attributes(
			branch,
			*STATIC_CAST(CommaSeparatedGroupNode, received),
			*STATIC_CAST(CommaSeparatedGroupNode, expected),
			tab
		);
	case ale::ast::node_type_e::Subscripted_Variable:
		return compare_attributes(
			branch,
			*STATIC_CAST(SubscriptedVariableNode, received),
			*STATIC_CAST(SubscriptedVariableNode, expected),
			tab
		);
	case ale::ast::node_type_e::Program:
		return compare_attributes(
			branch,
			*STATIC_CAST(ProgramNode, received),
			*STATIC_CAST(ProgramNode, expected),
			tab
		);

		// ternary nodes

	case ale::ast::node_type_e::If_Else_Statement:
		return compare_attributes(
			branch,
			*STATIC_CAST(IfElseNode, received),
			*STATIC_CAST(IfElseNode, expected),
			tab
		);

		// binary nodes

	case ale::ast::node_type_e::Assignation:
		return compare_attributes(
			branch,
			*STATIC_CAST(AssignationNode, received),
			*STATIC_CAST(AssignationNode, expected),
			tab
		);
	case ale::ast::node_type_e::Declaration_Declare:
	case ale::ast::node_type_e::Declaration_Const:
	case ale::ast::node_type_e::Declaration_Let:
		return compare_attributes(
			branch,
			*STATIC_CAST(DeclarationNode, received),
			*STATIC_CAST(DeclarationNode, expected),
			tab
		);
	case ale::ast::node_type_e::Sequence:
		return compare_attributes(
			branch,
			*STATIC_CAST(SequenceNode, received),
			*STATIC_CAST(SequenceNode, expected),
			tab
		);
	case ale::ast::node_type_e::While_Loop:
		return compare_attributes(
			branch,
			*STATIC_CAST(WhileLoopNode, received),
			*STATIC_CAST(WhileLoopNode, expected),
			tab
		);

		// unary nodes

	case ale::ast::node_type_e::Negation:
		return compare_attributes(
			branch,
			*STATIC_CAST(NegationNode, received),
			*STATIC_CAST(NegationNode, expected),
			tab
		);
	case ale::ast::node_type_e::Negative:
		return compare_attributes(
			branch,
			*STATIC_CAST(NegativeNode, received),
			*STATIC_CAST(NegativeNode, expected),
			tab
		);
	case ale::ast::node_type_e::Positive:
		return compare_attributes(
			branch,
			*STATIC_CAST(PositiveNode, received),
			*STATIC_CAST(PositiveNode, expected),
			tab
		);

		// zeroary nodes

	case ale::ast::node_type_e::Literal_True:
		return compare_attributes(
			branch,
			*STATIC_CAST(LiteralTrueNode, received),
			*STATIC_CAST(LiteralTrueNode, expected),
			tab
		);
	case ale::ast::node_type_e::Literal_False:
		return compare_attributes(
			branch,
			*STATIC_CAST(LiteralFalseNode, received),
			*STATIC_CAST(LiteralFalseNode, expected),
			tab
		);
	case ale::ast::node_type_e::Literal_Signed_Integer:
		return compare_attributes(
			branch,
			*STATIC_CAST(LiteralSignedIntegerNode, received),
			*STATIC_CAST(LiteralSignedIntegerNode, expected),
			tab
		);

	case ale::ast::node_type_e::Literal_Unsigned_Integer:
		return compare_attributes(
			branch,
			*STATIC_CAST(LiteralUnsignedIntegerNode, received),
			*STATIC_CAST(LiteralUnsignedIntegerNode, expected),
			tab
		);
	case ale::ast::node_type_e::Literal_Decimal:
		return compare_attributes(
			branch,
			*STATIC_CAST(LiteralDecimalNode, received),
			*STATIC_CAST(LiteralDecimalNode, expected),
			tab
		);
	case ale::ast::node_type_e::Literal_String:
		return compare_attributes(
			branch,
			*STATIC_CAST(LiteralStringNode, received),
			*STATIC_CAST(LiteralStringNode, expected),
			tab
		);

	case ale::ast::node_type_e::Variable:
		return compare_attributes(
			branch,
			*STATIC_CAST(VariableNode, received),
			*STATIC_CAST(VariableNode, expected),
			tab
		);

		// hybrid nodes

	case ale::ast::node_type_e::Function:
		return compare_attributes(
			branch,
			*STATIC_CAST(FunctionNode, received),
			*STATIC_CAST(FunctionNode, expected),
			tab
		);

		// others

	case ale::ast::node_type_e::None:
		return make_bad_compare_result(FORMAT("Invalid '{}' node type.", t));
	}

	return make_bad_compare_result(FORMAT("Unhandled type {}.", t));
}

} // namespace tester
