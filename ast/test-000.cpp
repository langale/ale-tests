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

#include <ale/ast/expression-nodes/arithmetic/addition-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/subtraction-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/multiplication-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/division-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/exponentiation-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/modulus-node.hpp>
#include <ale/ast/expression-nodes/comparison/less-than-node.hpp>
#include <ale/ast/expression-nodes/comparison/less-equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/greater-than-node.hpp>
#include <ale/ast/expression-nodes/comparison/greater-equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/not-equal-node.hpp>
#include <ale/ast/expression-nodes/logical/and-node.hpp>
#include <ale/ast/expression-nodes/logical/or-node.hpp>
#include <ale/ast/structure-nodes/comma-separated-group-node.hpp>
#include <ale/ast/structure-nodes/program-node.hpp>
#include <ale/ast/structure-nodes/subscope-modifier-node.hpp>
#include <ale/ast/constant-nodes/subscripted-variable-node.hpp>

#include <ale/ast/control-flow-nodes/if-else-node.hpp>

#include <ale/ast/structure-nodes/declaration-const-node.hpp>
#include <ale/ast/structure-nodes/declaration-declare-node.hpp>
#include <ale/ast/structure-nodes/declaration-let-node.hpp>
#include <ale/ast/structure-nodes/assignation-node.hpp>
#include <ale/ast/structure-nodes/sequence-node.hpp>
#include <ale/ast/control-flow-nodes/while-loop-node.hpp>

#include <ale/ast/expression-nodes/logical/negation-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/negative-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/positive-node.hpp>

#include <ale/ast/constant-nodes/literals/string-node.hpp>
#include <ale/ast/constant-nodes/literals/decimal-node.hpp>
#include <ale/ast/constant-nodes/literals/unsigned-integer-node.hpp>
#include <ale/ast/constant-nodes/literals/signed-integer-node.hpp>
#include <ale/ast/constant-nodes/literals/false-node.hpp>
#include <ale/ast/constant-nodes/literals/true-node.hpp>
#include <ale/ast/constant-nodes/variable-node.hpp>

#include <ale/ast/structure-nodes/function-node.hpp>

#include <ale/ast/utils/node-is-type.hpp>

using namespace ale::ast;

template <typename node_t>
[[nodiscard]] constexpr node_type_e get_node_type() noexcept
{
	node_t n;
	return n.get_node_type();
}

static_assert(get_node_type<VariableNode>() == node_type_e::Variable);
static_assert(get_node_type<LiteralTrueNode>() == node_type_e::Literal_True);
static_assert(get_node_type<LiteralFalseNode>() == node_type_e::Literal_False);
static_assert(get_node_type<LiteralStringNode>() == node_type_e::Literal_String);
static_assert(get_node_type<LiteralUnsignedIntegerNode>() == node_type_e::Literal_Unsigned_Integer);
static_assert(get_node_type<LiteralSignedIntegerNode>() == node_type_e::Literal_Signed_Integer);
static_assert(get_node_type<LiteralDecimalNode>() == node_type_e::Literal_Decimal);

static_assert(get_node_type<PositiveNode>() == node_type_e::Positive);
static_assert(get_node_type<NegativeNode>() == node_type_e::Negative);
static_assert(get_node_type<NegationNode>() == node_type_e::Negation);

static_assert(get_node_type<SequenceNode>() == node_type_e::Sequence);
static_assert(get_node_type<WhileLoopNode>() == node_type_e::While_Loop);
static_assert(get_node_type<AssignationNode>() == node_type_e::Assignation);
static_assert(get_node_type<DeclarationLetNode>() == node_type_e::Declaration_Let);
static_assert(get_node_type<DeclarationDeclareNode>() == node_type_e::Declaration_Declare);
static_assert(get_node_type<DeclarationConstNode>() == node_type_e::Declaration_Const);

static_assert(get_node_type<IfElseNode>() == node_type_e::If_Else_Statement);

static_assert(get_node_type<ArithmeticAdditionNode>() == node_type_e::Arithmetic_Addition);
static_assert(get_node_type<ArithmeticSubtractionNode>() == node_type_e::Arithmetic_Subtraction);
static_assert(get_node_type<ArithmeticMultiplicationNode>() == node_type_e::Arithmetic_Multiplication);
static_assert(get_node_type<ArithmeticDivisionNode>() == node_type_e::Arithmetic_Division);
static_assert(get_node_type<ArithmeticExponentiationNode>() == node_type_e::Arithmetic_Exponentiation);
static_assert(get_node_type<ArithmeticModulusNode>() == node_type_e::Arithmetic_Modulus);
static_assert(get_node_type<ComparisonEqualNode>() == node_type_e::Comparison_Equal);
static_assert(get_node_type<ComparisonNotEqualNode>() == node_type_e::Comparison_Not_Equal);
static_assert(get_node_type<ComparisonLessThanNode>() == node_type_e::Comparison_Less_Than);
static_assert(get_node_type<ComparisonLessEqualNode>() == node_type_e::Comparison_Less_Equal);
static_assert(get_node_type<ComparisonGreaterThanNode>() == node_type_e::Comparison_Greater_Than);
static_assert(get_node_type<ComparisonGreaterEqualNode>() == node_type_e::Comparison_Greater_Equal);
static_assert(get_node_type<LogicalAndNode>() == node_type_e::Logical_And);
static_assert(get_node_type<LogicalOrNode>() == node_type_e::Logical_Or);
static_assert(get_node_type<CommaSeparatedGroupNode>() == node_type_e::Comma_Separated_Group);
static_assert(get_node_type<ProgramNode>() == node_type_e::Program);
static_assert(get_node_type<SubscopeModifierNode>() == node_type_e::Subscope_Modifier);
static_assert(get_node_type<SubscriptedVariableNode>() == node_type_e::Subscripted_Variable);

static_assert(get_node_type<FunctionNode>() == node_type_e::Function);

// ----------------------------------------------------------------------

static_assert(is_node_zeroary(get_node_type<VariableNode>()));
static_assert(is_node_zeroary(get_node_type<LiteralTrueNode>()));
static_assert(is_node_zeroary(get_node_type<LiteralFalseNode>()));
static_assert(is_node_zeroary(get_node_type<LiteralStringNode>()));
static_assert(is_node_zeroary(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(is_node_zeroary(get_node_type<LiteralSignedIntegerNode>()));
static_assert(is_node_zeroary(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_zeroary(get_node_type<PositiveNode>()));
static_assert(not is_node_zeroary(get_node_type<NegativeNode>()));
static_assert(not is_node_zeroary(get_node_type<NegationNode>()));

static_assert(not is_node_zeroary(get_node_type<SequenceNode>()));
static_assert(not is_node_zeroary(get_node_type<WhileLoopNode>()));
static_assert(not is_node_zeroary(get_node_type<AssignationNode>()));
static_assert(not is_node_zeroary(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_zeroary(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_zeroary(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_zeroary(get_node_type<IfElseNode>()));

static_assert(not is_node_zeroary(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_zeroary(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_zeroary(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_zeroary(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_zeroary(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_zeroary(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_zeroary(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_zeroary(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_zeroary(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_zeroary(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_zeroary(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_zeroary(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_zeroary(get_node_type<LogicalAndNode>()));
static_assert(not is_node_zeroary(get_node_type<LogicalOrNode>()));
static_assert(not is_node_zeroary(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_zeroary(get_node_type<ProgramNode>()));
static_assert(not is_node_zeroary(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_zeroary(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_zeroary(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_numerical_literal(get_node_type<VariableNode>()));
static_assert(is_node_numerical_literal(get_node_type<LiteralTrueNode>()));
static_assert(is_node_numerical_literal(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_numerical_literal(get_node_type<LiteralStringNode>()));
static_assert(is_node_numerical_literal(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(is_node_numerical_literal(get_node_type<LiteralSignedIntegerNode>()));
static_assert(is_node_numerical_literal(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_numerical_literal(get_node_type<PositiveNode>()));
static_assert(not is_node_numerical_literal(get_node_type<NegativeNode>()));
static_assert(not is_node_numerical_literal(get_node_type<NegationNode>()));

static_assert(not is_node_numerical_literal(get_node_type<SequenceNode>()));
static_assert(not is_node_numerical_literal(get_node_type<WhileLoopNode>()));
static_assert(not is_node_numerical_literal(get_node_type<AssignationNode>()));
static_assert(not is_node_numerical_literal(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_numerical_literal(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_numerical_literal(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_numerical_literal(get_node_type<IfElseNode>()));

static_assert(not is_node_numerical_literal(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_numerical_literal(get_node_type<LogicalAndNode>()));
static_assert(not is_node_numerical_literal(get_node_type<LogicalOrNode>()));
static_assert(not is_node_numerical_literal(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_numerical_literal(get_node_type<ProgramNode>()));
static_assert(not is_node_numerical_literal(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_numerical_literal(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_numerical_literal(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_unary(get_node_type<VariableNode>()));
static_assert(not is_node_unary(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_unary(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_unary(get_node_type<LiteralStringNode>()));
static_assert(not is_node_unary(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_unary(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_unary(get_node_type<LiteralDecimalNode>()));

static_assert(is_node_unary(get_node_type<PositiveNode>()));
static_assert(is_node_unary(get_node_type<NegativeNode>()));
static_assert(is_node_unary(get_node_type<NegationNode>()));

static_assert(not is_node_unary(get_node_type<SequenceNode>()));
static_assert(not is_node_unary(get_node_type<WhileLoopNode>()));
static_assert(not is_node_unary(get_node_type<AssignationNode>()));
static_assert(not is_node_unary(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_unary(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_unary(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_unary(get_node_type<IfElseNode>()));

static_assert(not is_node_unary(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_unary(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_unary(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_unary(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_unary(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_unary(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_unary(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_unary(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_unary(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_unary(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_unary(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_unary(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_unary(get_node_type<LogicalAndNode>()));
static_assert(not is_node_unary(get_node_type<LogicalOrNode>()));
static_assert(not is_node_unary(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_unary(get_node_type<ProgramNode>()));
static_assert(not is_node_unary(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_unary(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_unary(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_binary(get_node_type<VariableNode>()));
static_assert(not is_node_binary(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_binary(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_binary(get_node_type<LiteralStringNode>()));
static_assert(not is_node_binary(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_binary(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_binary(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_binary(get_node_type<PositiveNode>()));
static_assert(not is_node_binary(get_node_type<NegativeNode>()));
static_assert(not is_node_binary(get_node_type<NegationNode>()));

static_assert(is_node_binary(get_node_type<SequenceNode>()));
static_assert(is_node_binary(get_node_type<WhileLoopNode>()));
static_assert(is_node_binary(get_node_type<AssignationNode>()));
static_assert(is_node_binary(get_node_type<DeclarationLetNode>()));
static_assert(is_node_binary(get_node_type<DeclarationDeclareNode>()));
static_assert(is_node_binary(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_binary(get_node_type<IfElseNode>()));

static_assert(not is_node_binary(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_binary(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_binary(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_binary(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_binary(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_binary(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_binary(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_binary(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_binary(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_binary(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_binary(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_binary(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_binary(get_node_type<LogicalAndNode>()));
static_assert(not is_node_binary(get_node_type<LogicalOrNode>()));
static_assert(not is_node_binary(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_binary(get_node_type<ProgramNode>()));
static_assert(not is_node_binary(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_binary(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_binary(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_ternary(get_node_type<VariableNode>()));
static_assert(not is_node_ternary(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_ternary(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_ternary(get_node_type<LiteralStringNode>()));
static_assert(not is_node_ternary(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_ternary(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_ternary(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_ternary(get_node_type<PositiveNode>()));
static_assert(not is_node_ternary(get_node_type<NegativeNode>()));
static_assert(not is_node_ternary(get_node_type<NegationNode>()));

static_assert(not is_node_ternary(get_node_type<SequenceNode>()));
static_assert(not is_node_ternary(get_node_type<WhileLoopNode>()));
static_assert(not is_node_ternary(get_node_type<AssignationNode>()));
static_assert(not is_node_ternary(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_ternary(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_ternary(get_node_type<DeclarationConstNode>()));

static_assert(is_node_ternary(get_node_type<IfElseNode>()));

static_assert(not is_node_ternary(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_ternary(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_ternary(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_ternary(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_ternary(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_ternary(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_ternary(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_ternary(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_ternary(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_ternary(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_ternary(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_ternary(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_ternary(get_node_type<LogicalAndNode>()));
static_assert(not is_node_ternary(get_node_type<LogicalOrNode>()));
static_assert(not is_node_ternary(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_ternary(get_node_type<ProgramNode>()));
static_assert(not is_node_ternary(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_ternary(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_ternary(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_n_ary(get_node_type<VariableNode>()));
static_assert(not is_node_n_ary(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_n_ary(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_n_ary(get_node_type<LiteralStringNode>()));
static_assert(not is_node_n_ary(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_n_ary(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_n_ary(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_n_ary(get_node_type<PositiveNode>()));
static_assert(not is_node_n_ary(get_node_type<NegativeNode>()));
static_assert(not is_node_n_ary(get_node_type<NegationNode>()));

static_assert(not is_node_n_ary(get_node_type<SequenceNode>()));
static_assert(not is_node_n_ary(get_node_type<WhileLoopNode>()));
static_assert(not is_node_n_ary(get_node_type<AssignationNode>()));
static_assert(not is_node_n_ary(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_n_ary(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_n_ary(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_n_ary(get_node_type<IfElseNode>()));

static_assert(is_node_n_ary(get_node_type<ArithmeticAdditionNode>()));
static_assert(is_node_n_ary(get_node_type<ArithmeticSubtractionNode>()));
static_assert(is_node_n_ary(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(is_node_n_ary(get_node_type<ArithmeticDivisionNode>()));
static_assert(is_node_n_ary(get_node_type<ArithmeticExponentiationNode>()));
static_assert(is_node_n_ary(get_node_type<ArithmeticModulusNode>()));
static_assert(is_node_n_ary(get_node_type<ComparisonEqualNode>()));
static_assert(is_node_n_ary(get_node_type<ComparisonNotEqualNode>()));
static_assert(is_node_n_ary(get_node_type<ComparisonLessThanNode>()));
static_assert(is_node_n_ary(get_node_type<ComparisonLessEqualNode>()));
static_assert(is_node_n_ary(get_node_type<ComparisonGreaterThanNode>()));
static_assert(is_node_n_ary(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(is_node_n_ary(get_node_type<LogicalAndNode>()));
static_assert(is_node_n_ary(get_node_type<LogicalOrNode>()));
static_assert(is_node_n_ary(get_node_type<CommaSeparatedGroupNode>()));
static_assert(is_node_n_ary(get_node_type<ProgramNode>()));
static_assert(is_node_n_ary(get_node_type<SubscopeModifierNode>()));
static_assert(is_node_n_ary(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_n_ary(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_arithmetic(get_node_type<VariableNode>()));
static_assert(not is_node_arithmetic(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_arithmetic(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_arithmetic(get_node_type<LiteralStringNode>()));
static_assert(not is_node_arithmetic(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_arithmetic(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_arithmetic(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_arithmetic(get_node_type<PositiveNode>()));
static_assert(not is_node_arithmetic(get_node_type<NegativeNode>()));
static_assert(not is_node_arithmetic(get_node_type<NegationNode>()));

static_assert(not is_node_arithmetic(get_node_type<SequenceNode>()));
static_assert(not is_node_arithmetic(get_node_type<WhileLoopNode>()));
static_assert(not is_node_arithmetic(get_node_type<AssignationNode>()));
static_assert(not is_node_arithmetic(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_arithmetic(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_arithmetic(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_arithmetic(get_node_type<IfElseNode>()));

static_assert(is_node_arithmetic(get_node_type<ArithmeticAdditionNode>()));
static_assert(is_node_arithmetic(get_node_type<ArithmeticSubtractionNode>()));
static_assert(is_node_arithmetic(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(is_node_arithmetic(get_node_type<ArithmeticDivisionNode>()));
static_assert(is_node_arithmetic(get_node_type<ArithmeticExponentiationNode>()));
static_assert(is_node_arithmetic(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_arithmetic(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_arithmetic(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_arithmetic(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_arithmetic(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_arithmetic(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_arithmetic(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_arithmetic(get_node_type<LogicalAndNode>()));
static_assert(not is_node_arithmetic(get_node_type<LogicalOrNode>()));
static_assert(not is_node_arithmetic(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_arithmetic(get_node_type<ProgramNode>()));
static_assert(not is_node_arithmetic(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_arithmetic(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_arithmetic(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_comparison(get_node_type<VariableNode>()));
static_assert(not is_node_comparison(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_comparison(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_comparison(get_node_type<LiteralStringNode>()));
static_assert(not is_node_comparison(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_comparison(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_comparison(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_comparison(get_node_type<PositiveNode>()));
static_assert(not is_node_comparison(get_node_type<NegativeNode>()));
static_assert(not is_node_comparison(get_node_type<NegationNode>()));

static_assert(not is_node_comparison(get_node_type<SequenceNode>()));
static_assert(not is_node_comparison(get_node_type<WhileLoopNode>()));
static_assert(not is_node_comparison(get_node_type<AssignationNode>()));
static_assert(not is_node_comparison(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_comparison(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_comparison(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_comparison(get_node_type<IfElseNode>()));

static_assert(not is_node_comparison(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_comparison(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_comparison(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_comparison(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_comparison(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_comparison(get_node_type<ArithmeticModulusNode>()));
static_assert(is_node_comparison(get_node_type<ComparisonEqualNode>()));
static_assert(is_node_comparison(get_node_type<ComparisonNotEqualNode>()));
static_assert(is_node_comparison(get_node_type<ComparisonLessThanNode>()));
static_assert(is_node_comparison(get_node_type<ComparisonLessEqualNode>()));
static_assert(is_node_comparison(get_node_type<ComparisonGreaterThanNode>()));
static_assert(is_node_comparison(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_comparison(get_node_type<LogicalAndNode>()));
static_assert(not is_node_comparison(get_node_type<LogicalOrNode>()));
static_assert(not is_node_comparison(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_comparison(get_node_type<ProgramNode>()));
static_assert(not is_node_comparison(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_comparison(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_comparison(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_logical(get_node_type<VariableNode>()));
static_assert(not is_node_logical(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_logical(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_logical(get_node_type<LiteralStringNode>()));
static_assert(not is_node_logical(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_logical(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_logical(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_logical(get_node_type<PositiveNode>()));
static_assert(not is_node_logical(get_node_type<NegativeNode>()));
static_assert(not is_node_logical(get_node_type<NegationNode>()));

static_assert(not is_node_logical(get_node_type<SequenceNode>()));
static_assert(not is_node_logical(get_node_type<WhileLoopNode>()));
static_assert(not is_node_logical(get_node_type<AssignationNode>()));
static_assert(not is_node_logical(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_logical(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_logical(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_logical(get_node_type<IfElseNode>()));

static_assert(not is_node_logical(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_logical(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_logical(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_logical(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_logical(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_logical(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_logical(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_logical(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_logical(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_logical(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_logical(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_logical(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(is_node_logical(get_node_type<LogicalAndNode>()));
static_assert(is_node_logical(get_node_type<LogicalOrNode>()));
static_assert(not is_node_logical(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_logical(get_node_type<ProgramNode>()));
static_assert(not is_node_logical(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_logical(get_node_type<SubscriptedVariableNode>()));

static_assert(not is_node_logical(get_node_type<FunctionNode>()));

// ----------------------------------------------------------------------

static_assert(not is_node_hybrid(get_node_type<VariableNode>()));
static_assert(not is_node_hybrid(get_node_type<LiteralTrueNode>()));
static_assert(not is_node_hybrid(get_node_type<LiteralFalseNode>()));
static_assert(not is_node_hybrid(get_node_type<LiteralStringNode>()));
static_assert(not is_node_hybrid(get_node_type<LiteralUnsignedIntegerNode>()));
static_assert(not is_node_hybrid(get_node_type<LiteralSignedIntegerNode>()));
static_assert(not is_node_hybrid(get_node_type<LiteralDecimalNode>()));

static_assert(not is_node_hybrid(get_node_type<PositiveNode>()));
static_assert(not is_node_hybrid(get_node_type<NegativeNode>()));
static_assert(not is_node_hybrid(get_node_type<NegationNode>()));

static_assert(not is_node_hybrid(get_node_type<SequenceNode>()));
static_assert(not is_node_hybrid(get_node_type<WhileLoopNode>()));
static_assert(not is_node_hybrid(get_node_type<AssignationNode>()));
static_assert(not is_node_hybrid(get_node_type<DeclarationLetNode>()));
static_assert(not is_node_hybrid(get_node_type<DeclarationDeclareNode>()));
static_assert(not is_node_hybrid(get_node_type<DeclarationConstNode>()));

static_assert(not is_node_hybrid(get_node_type<IfElseNode>()));

static_assert(not is_node_hybrid(get_node_type<ArithmeticAdditionNode>()));
static_assert(not is_node_hybrid(get_node_type<ArithmeticSubtractionNode>()));
static_assert(not is_node_hybrid(get_node_type<ArithmeticMultiplicationNode>()));
static_assert(not is_node_hybrid(get_node_type<ArithmeticDivisionNode>()));
static_assert(not is_node_hybrid(get_node_type<ArithmeticExponentiationNode>()));
static_assert(not is_node_hybrid(get_node_type<ArithmeticModulusNode>()));
static_assert(not is_node_hybrid(get_node_type<ComparisonEqualNode>()));
static_assert(not is_node_hybrid(get_node_type<ComparisonNotEqualNode>()));
static_assert(not is_node_hybrid(get_node_type<ComparisonLessThanNode>()));
static_assert(not is_node_hybrid(get_node_type<ComparisonLessEqualNode>()));
static_assert(not is_node_hybrid(get_node_type<ComparisonGreaterThanNode>()));
static_assert(not is_node_hybrid(get_node_type<ComparisonGreaterEqualNode>()));
static_assert(not is_node_hybrid(get_node_type<LogicalAndNode>()));
static_assert(not is_node_hybrid(get_node_type<LogicalOrNode>()));
static_assert(not is_node_hybrid(get_node_type<CommaSeparatedGroupNode>()));
static_assert(not is_node_hybrid(get_node_type<ProgramNode>()));
static_assert(not is_node_hybrid(get_node_type<SubscopeModifierNode>()));
static_assert(not is_node_hybrid(get_node_type<SubscriptedVariableNode>()));

static_assert(is_node_hybrid(get_node_type<FunctionNode>()));

int main() {
	return 0;
}
