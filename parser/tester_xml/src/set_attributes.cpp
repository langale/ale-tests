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

#include <print>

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
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>
#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/utils/string_to_numeric.hpp>

#include <tests/parser/tester_xml/src/tag_functions.hpp>

namespace tester {

[[nodiscard]] static bool find_m_type(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_type");
}

[[nodiscard]] static bool find_m_operator(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_operator");
}

[[nodiscard]] static bool find_m_value(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_value");
}

[[nodiscard]] static bool find_m_bits(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_bits");
}

[[nodiscard]] static bool find_m_name(const pugi::xml_attribute& attr)
{
	return find_tag(attr, "m_name");
}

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
	auto value_str = node.find_attribute(find_m_name).as_string();
	n.set_variable_name(std::move(value_str));
}
void set_attrs(const xml&, ale::ast::ProgramNode&) { }

// Ternary nodes

void set_attrs(const xml&, ale::ast::IfElseNode&) { }

// Binary nodes

void set_attrs(const xml&, ale::ast::AssignationNode&) { }
void set_attrs(const xml& node, ale::ast::DeclarationNode& n)
{
	const auto s = node.find_attribute(find_m_type).as_string();
	n.set_type(std::move(s));
}
void set_attrs(const xml& node, ale::ast::SequenceNode& n)
{
	const auto s = node.find_attribute(find_m_operator).as_string();
	const auto t = ale::ast::string_to_node_type(s);
#if defined DEBUG
	assert(t.has_value());
#endif

	n.set_operator_type(*t);
}
void set_attrs(const xml&, ale::ast::WhileLoopNode&) { }

// Unary nodes

void set_attrs(const xml&, ale::ast::NegationNode&) { }
void set_attrs(const xml&, ale::ast::NegativeNode&) { }
void set_attrs(const xml&, ale::ast::PositiveNode&) { }

// Zero ary nodes

std::optional<ale::ast::bits_e> string_to_bits(const std::string& s)
{
	if (s == "64") {
		return ale::ast::bits_e::b64;
	}
	if (s == "32") {
		return ale::ast::bits_e::b32;
	}
	if (s == "16") {
		return ale::ast::bits_e::b16;
	}
	if (s == "8") {
		return ale::ast::bits_e::b8;
	}
	return {};
}

void set_attrs(const xml&, ale::ast::TrueNode&) { }
void set_attrs(const xml&, ale::ast::FalseNode&) { }
void set_attrs(const xml& node, ale::ast::LiteralSignedIntegerNode& n)
{
	const auto value_str = node.find_attribute(find_m_value).as_string();
	const std::optional<int64_t> value =
		ale::utils::parse_value<int64_t>(value_str);
#if defined DEBUG
	assert(value.has_value());
#endif

	const auto bits_str = node.find_attribute(find_m_bits).as_string();
	const std::optional<ale::ast::bits_e> bits = string_to_bits(bits_str);
#if defined DEBUG
	assert(bits.has_value());
#endif

	n.set_value(*value);
	n.set_num_bits(*bits);
}
void set_attrs(const xml& node, ale::ast::LiteralUnsignedIntegerNode& n)
{
	const auto value_str = node.find_attribute(find_m_value).as_string();
	const std::optional<uint64_t> value =
		ale::utils::parse_value<uint64_t>(value_str);
#if defined DEBUG
	assert(value.has_value());
#endif

	const auto bits_str = node.find_attribute(find_m_bits).as_string();
	const std::optional<ale::ast::bits_e> bits = string_to_bits(bits_str);
#if defined DEBUG
	assert(bits.has_value());
#endif

	n.set_value(*value);
	n.set_num_bits(*bits);
}
void set_attrs(const xml& node, ale::ast::LiteralDecimalNode& n)
{
	const auto value_str = node.find_attribute(find_m_value).as_string();
	const std::optional<double> value =
		ale::utils::parse_value<double>(value_str);
#if defined DEBUG
	assert(value.has_value());
#endif

	const auto bits_str = node.find_attribute(find_m_bits).as_string();
	const std::optional<ale::ast::bits_e> bits = string_to_bits(bits_str);
#if defined DEBUG
	assert(bits.has_value());
#endif

	n.set_value(*value);
	n.set_num_bits(*bits);
}
void set_attrs(const xml& node, ale::ast::LiteralStringNode& n)
{
	auto value_str = node.find_attribute(find_m_value).as_string();
	n.set_value(std::move(value_str));
}
void set_attrs(const xml& node, ale::ast::VariableNode& n)
{
	auto value_str = node.find_attribute(find_m_name).as_string();
	n.set_variable_name(std::move(value_str));
}

#define DYNAMIC_CAST(type, n) dynamic_cast<ale::ast::type *>(n.get())

void set_attributes(
	const pugi::xml_node& node, std::unique_ptr<ale::ast::Node>& n
)
{
	const auto t = n->get_node_type();
	switch (t) {
		// n-ary nodes
	case ale::ast::node_type_e::Arithmetic_Addition:
		set_attrs(node, *DYNAMIC_CAST(ArithmeticAdditionNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Subtraction:
		set_attrs(node, *DYNAMIC_CAST(ArithmeticSubtractionNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Multiplication:
		set_attrs(node, *DYNAMIC_CAST(ArithmeticMultiplicationNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Division:
		set_attrs(node, *DYNAMIC_CAST(ArithmeticDivisionNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Exponentiation:
		set_attrs(node, *DYNAMIC_CAST(ArithmeticExponentiationNode, n));
		break;
	case ale::ast::node_type_e::Arithmetic_Modulus:
		set_attrs(node, *DYNAMIC_CAST(ArithmeticModulusNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Equal:
		set_attrs(node, *DYNAMIC_CAST(ComparisonEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Not_Equal:
		set_attrs(node, *DYNAMIC_CAST(ComparisonNotEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Less_Equal:
		set_attrs(node, *DYNAMIC_CAST(ComparisonLessEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Less_Than:
		set_attrs(node, *DYNAMIC_CAST(ComparisonLessThanNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Greater_Equal:
		set_attrs(node, *DYNAMIC_CAST(ComparisonGreaterEqualNode, n));
		break;
	case ale::ast::node_type_e::Comparison_Greater_Than:
		set_attrs(node, *DYNAMIC_CAST(ComparisonGreaterThanNode, n));
		break;
	case ale::ast::node_type_e::Logical_And:
		set_attrs(node, *DYNAMIC_CAST(LogicalAndNode, n));
		break;
	case ale::ast::node_type_e::Logical_Or:
		set_attrs(node, *DYNAMIC_CAST(LogicalOrNode, n));
		break;
	case ale::ast::node_type_e::Subscope_Modifier:
		set_attrs(node, *DYNAMIC_CAST(SubscopeModifierNode, n));
		break;
	case ale::ast::node_type_e::Comma_Separated_Group:
		set_attrs(node, *DYNAMIC_CAST(CommaSeparatedGroupNode, n));
		break;
	case ale::ast::node_type_e::Subscripted_Variable:
		set_attrs(node, *DYNAMIC_CAST(SubscriptedVariableNode, n));
		break;
	case ale::ast::node_type_e::Program:
		set_attrs(node, *DYNAMIC_CAST(ProgramNode, n));
		break;

		// ternary nodes

	case ale::ast::node_type_e::If_Else_Statement:
		set_attrs(node, *DYNAMIC_CAST(IfElseNode, n));
		break;

		// binary nodes

	case ale::ast::node_type_e::Assignation:
		set_attrs(node, *DYNAMIC_CAST(AssignationNode, n));
		break;
	case ale::ast::node_type_e::Declaration_Declare:
		set_attrs(node, *DYNAMIC_CAST(DeclarationNode, n));
		break;
	case ale::ast::node_type_e::Declaration_Const:
		set_attrs(node, *DYNAMIC_CAST(DeclarationNode, n));
		break;
	case ale::ast::node_type_e::Declaration_Let:
		set_attrs(node, *DYNAMIC_CAST(DeclarationNode, n));
		break;
	case ale::ast::node_type_e::Sequence:
		set_attrs(node, *DYNAMIC_CAST(SequenceNode, n));
		break;
	case ale::ast::node_type_e::While_Loop:
		set_attrs(node, *DYNAMIC_CAST(WhileLoopNode, n));
		break;

		// unary nodes

	case ale::ast::node_type_e::Negation:
		set_attrs(node, *DYNAMIC_CAST(NegationNode, n));
		break;
	case ale::ast::node_type_e::Negative:
		set_attrs(node, *DYNAMIC_CAST(NegativeNode, n));
		break;
	case ale::ast::node_type_e::Positive:
		set_attrs(node, *DYNAMIC_CAST(PositiveNode, n));
		break;

		// zeroary nodes

	case ale::ast::node_type_e::Literal_True:
		set_attrs(node, *DYNAMIC_CAST(TrueNode, n));
		break;
	case ale::ast::node_type_e::Literal_False:
		set_attrs(node, *DYNAMIC_CAST(FalseNode, n));
		break;
	case ale::ast::node_type_e::Literal_Signed_Integer:
		set_attrs(node, *DYNAMIC_CAST(LiteralSignedIntegerNode, n));
		break;
	case ale::ast::node_type_e::Literal_Unsigned_Integer:
		set_attrs(node, *DYNAMIC_CAST(LiteralUnsignedIntegerNode, n));
		break;
	case ale::ast::node_type_e::Literal_Decimal:
		set_attrs(node, *DYNAMIC_CAST(LiteralDecimalNode, n));
		break;
	case ale::ast::node_type_e::Literal_String:
		set_attrs(node, *DYNAMIC_CAST(LiteralStringNode, n));
		break;
	case ale::ast::node_type_e::Variable:
		set_attrs(node, *DYNAMIC_CAST(VariableNode, n));
		break;

		// others

	case ale::ast::node_type_e::None: break;
	}
}

} // namespace tester
