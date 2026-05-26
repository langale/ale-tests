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

#include <ranges>

#include "pugixml.hpp"

// n-ary nodes
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/ProgramNode.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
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
#include <ale/ast/zero_ary_nodes/literal_nodes/LiteralStringNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralFalseNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralTrueNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/utils/bits_to_string.hpp>
#include <ale/utils/string_to_numeric.hpp>
// zero ary nodes
#include <ale/ast/hybrid_nodes/FunctionNode.hpp>

#include <ale/ast/utils/node_type_to_string.hpp>

#include "parser/tester_xml/src/tag_functions.hpp"

namespace tester {

using xml = pugi::xml_node;

// N-ary nodes

void set_attrs(const xml&, ale::ast::ArithmeticAdditionNode&) { }
void set_attrs(const xml&, ale::ast::ArithmeticSubtractionNode&) { }
void set_attrs(const xml&, ale::ast::ArithmeticMultiplicationNode&) { }
void set_attrs(const xml&, ale::ast::ArithmeticDivisionNode&) { }
void set_attrs(const xml&, ale::ast::ArithmeticExponentiationNode&) { }
void set_attrs(const xml&, ale::ast::ArithmeticModulusNode&) { }
void set_attrs(const xml&, ale::ast::ComparisonEqualNode&) { }
void set_attrs(const xml&, ale::ast::ComparisonNotEqualNode&) { }
void set_attrs(const xml&, ale::ast::ComparisonLessEqualNode&) { }
void set_attrs(const xml&, ale::ast::ComparisonLessThanNode&) { }
void set_attrs(const xml&, ale::ast::ComparisonGreaterEqualNode&) { }
void set_attrs(const xml&, ale::ast::ComparisonGreaterThanNode&) { }
void set_attrs(const xml&, ale::ast::LogicalAndNode&) { }
void set_attrs(const xml&, ale::ast::LogicalOrNode&) { }
void set_attrs(const xml&, ale::ast::SubscopeModifierNode&) { }
void set_attrs(const xml&, ale::ast::CommaSeparatedGroupNode&) { }
void set_attrs(const xml& node, ale::ast::SubscriptedVariableNode& n)
{
	auto value_str = node.find_attribute(find_name).as_string();
	n.set_variable_name(value_str);

	const std::string_view indices_order_str =
		node.find_attribute(find_indices_order).as_string();

	std::vector<size_t> idxs_order;
	static constexpr std::string_view delim{","};
	for (const auto exception : std::views::split(indices_order_str, delim)) {
		const auto res =
			ale::utils::parse_value<size_t>(std::string_view{exception});
		if (res) {
			idxs_order.push_back(*res);
		}
	}
	n.set_indices_order(std::move(idxs_order));
}
void set_attrs(const xml&, ale::ast::ProgramNode&) { }

// Ternary nodes

void set_attrs(const xml&, ale::ast::IfElseNode&) { }

// Binary nodes

void set_attrs(const xml&, ale::ast::AssignationNode&) { }
void set_attrs(const xml& node, ale::ast::DeclarationNode& n)
{
	const auto var_type_str =
		node.find_attribute(find_variable_type).as_string();
	n.set_variable_type(var_type_str);
}
void set_attrs(const xml& node, ale::ast::SequenceNode& n)
{
	const auto op_str = node.find_attribute(find_operator).as_string();
	const auto t = ale::ast::string_to_node_type(op_str);
#if defined DEBUG
	assert(t.has_value());
#endif
	n.set_operator_type(*t);

	const auto depth_str = node.find_attribute(find_depth).as_string();
	const auto res =
		ale::utils::parse_value<size_t>(std::string_view{depth_str});
	if (res) {
		n.set_depth(*res);
	}
}
void set_attrs(const xml&, ale::ast::WhileLoopNode&) { }

// Unary nodes

void set_attrs(const xml&, ale::ast::NegationNode&) { }
void set_attrs(const xml&, ale::ast::NegativeNode&) { }
void set_attrs(const xml&, ale::ast::PositiveNode&) { }

// Zero ary nodes

void set_attrs(const xml&, ale::ast::LiteralTrueNode&) { }
void set_attrs(const xml&, ale::ast::LiteralFalseNode&) { }
void set_attrs(const xml& node, ale::ast::LiteralSignedIntegerNode& n)
{
	const auto value_str = node.find_attribute(find_value).as_string();
	const std::optional<int64_t> value_w =
		ale::utils::parse_value<int64_t>(value_str);
#if defined DEBUG
	assert(value_w.has_value());
#endif

	const auto bits_str = node.find_attribute(find_bits).as_string();
	const auto bits = ale::ast::string_to_bits(bits_str);
#if defined DEBUG
	assert(bits.has_value());
#endif

	n.set_value(*value_w);
	n.set_num_bits(*bits);
}
void set_attrs(const xml& node, ale::ast::LiteralUnsignedIntegerNode& n)
{
	const auto value_str = node.find_attribute(find_value).as_string();
	const std::optional<uint64_t> value_w =
		ale::utils::parse_value<uint64_t>(value_str);
#if defined DEBUG
	assert(value_w.has_value());
#endif

	const auto bits_str = node.find_attribute(find_bits).as_string();
	const auto bits = ale::ast::string_to_bits(bits_str);
#if defined DEBUG
	assert(bits.has_value());
#endif

	n.set_value(*value_w);
	n.set_num_bits(*bits);
}
void set_attrs(const xml& node, ale::ast::LiteralDecimalNode& n)
{
	const auto value_str = node.find_attribute(find_value).as_string();
	const std::optional<double> value_w =
		ale::utils::parse_value<double>(value_str);
#if defined DEBUG
	assert(value_w.has_value());
#endif

	const auto bits_str = node.find_attribute(find_bits).as_string();
	const auto bits = ale::ast::string_to_bits(bits_str);
#if defined DEBUG
	assert(bits.has_value());
#endif

	n.set_value(*value_w);
	n.set_num_bits(*bits);
}
void set_attrs(const xml& node, ale::ast::LiteralStringNode& n)
{
	auto value_str = node.find_attribute(find_value).as_string();
	n.set_value(value_str);
}
void set_attrs(const xml& node, ale::ast::VariableNode& n)
{
	const auto value_str = node.find_attribute(find_name).as_string();
	n.set_variable_name(value_str);
}

// Hybrid nodes

void set_attrs(const xml& node, ale::ast::FunctionNode& n)
{
	const auto name_str = node.find_attribute(find_name).as_string();
	n.set_name(name_str);

	const auto return_type = node.find_attribute(find_return_type).as_string();
	n.set_return_type(return_type);
}

#define STATIC_CAST(type, n) static_cast<ale::ast::type *>(n.get())

void set_attributes(
	const pugi::xml_node& node, std::unique_ptr<ale::ast::Node>& n
)
{
	const auto t = n->get_node_type();
	switch (t) {
		// n-ary nodes
	case ale::ast::node_type_e::Arithmetic_Addition:
		set_attrs(node, *STATIC_CAST(ArithmeticAdditionNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Subtraction:
		set_attrs(node, *STATIC_CAST(ArithmeticSubtractionNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Multiplication:
		set_attrs(node, *STATIC_CAST(ArithmeticMultiplicationNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Division:
		set_attrs(node, *STATIC_CAST(ArithmeticDivisionNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Exponentiation:
		set_attrs(node, *STATIC_CAST(ArithmeticExponentiationNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Modulus:
		set_attrs(node, *STATIC_CAST(ArithmeticModulusNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Equal:
		set_attrs(node, *STATIC_CAST(ComparisonEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Not_Equal:
		set_attrs(node, *STATIC_CAST(ComparisonNotEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Less_Equal:
		set_attrs(node, *STATIC_CAST(ComparisonLessEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Less_Than:
		set_attrs(node, *STATIC_CAST(ComparisonLessThanNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Greater_Equal:
		set_attrs(node, *STATIC_CAST(ComparisonGreaterEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Greater_Than:
		set_attrs(node, *STATIC_CAST(ComparisonGreaterThanNode, n));
		break;
	case ale::ast::node_type_e::Logical_And:
		set_attrs(node, *STATIC_CAST(LogicalAndNode, n));
		break;
	case ale::ast::node_type_e::Logical_Or:
		set_attrs(node, *STATIC_CAST(LogicalOrNode, n));
		break;
	case ale::ast::node_type_e::Subscope_Modifier:
		set_attrs(node, *STATIC_CAST(SubscopeModifierNode, n));
		break;
	case ale::ast::node_type_e::Comma_Separated_Group:
		set_attrs(node, *STATIC_CAST(CommaSeparatedGroupNode, n));
		break;
	case ale::ast::node_type_e::Subscripted_Variable:
		set_attrs(node, *STATIC_CAST(SubscriptedVariableNode, n));
		break;
	case ale::ast::node_type_e::Program:
		set_attrs(node, *STATIC_CAST(ProgramNode, n));
		break;

		// ternary nodes

	case ale::ast::node_type_e::If_Else_Statement:
		set_attrs(node, *STATIC_CAST(IfElseNode, n));
		break;

		// binary nodes

	case ale::ast::node_type_e::Assignation:
		set_attrs(node, *STATIC_CAST(AssignationNode, n));
		break;
	case ale::ast::node_type_e::Declaration_Declare:
	case ale::ast::node_type_e::Declaration_Const:
	case ale::ast::node_type_e::Declaration_Let:
		set_attrs(node, *STATIC_CAST(DeclarationNode, n));
		break;
	case ale::ast::node_type_e::Sequence:
		set_attrs(node, *STATIC_CAST(SequenceNode, n));
		break;
	case ale::ast::node_type_e::While_Loop:
		set_attrs(node, *STATIC_CAST(WhileLoopNode, n));
		break;

		// unary nodes

	case ale::ast::node_type_e::Negation:
		set_attrs(node, *STATIC_CAST(NegationNode, n));
		break;
	case ale::ast::node_type_e::Negative:
		set_attrs(node, *STATIC_CAST(NegativeNode, n));
		break;
	case ale::ast::node_type_e::Positive:
		set_attrs(node, *STATIC_CAST(PositiveNode, n));
		break;

		// zeroary nodes

	case ale::ast::node_type_e::Literal_True:
		set_attrs(node, *STATIC_CAST(LiteralTrueNode, n));
		break;
	case ale::ast::node_type_e::Literal_False:
		set_attrs(node, *STATIC_CAST(LiteralFalseNode, n));
		break;
	case ale::ast::node_type_e::Literal_Signed_Integer:
		set_attrs(node, *STATIC_CAST(LiteralSignedIntegerNode, n));
		break;
	case ale::ast::node_type_e::Literal_Unsigned_Integer:
		set_attrs(node, *STATIC_CAST(LiteralUnsignedIntegerNode, n));
		break;
	case ale::ast::node_type_e::Literal_Decimal:
		set_attrs(node, *STATIC_CAST(LiteralDecimalNode, n));
		break;
	case ale::ast::node_type_e::Literal_String:
		set_attrs(node, *STATIC_CAST(LiteralStringNode, n));
		break;
	case ale::ast::node_type_e::Variable:
		set_attrs(node, *STATIC_CAST(VariableNode, n));
		break;

		// hybrid

	case ale::ast::node_type_e::Function:
		set_attrs(node, *STATIC_CAST(FunctionNode, n));
		break;

		// others

	case ale::ast::node_type_e::None: break;
	}
}

} // namespace tester
