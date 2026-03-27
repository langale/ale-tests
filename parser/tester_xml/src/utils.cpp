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

#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/assignation.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/compounds.hpp>
#include <ale/parser/declaration.hpp>
#include <ale/parser/if_else_statement.hpp>
#include <ale/parser/instruction_block.hpp>
#include <ale/parser/program.hpp>
#include <ale/parser/sequence.hpp>
#include <ale/parser/variables.hpp>
#include <ale/parser/while_loop_statement.hpp>
#include <ale/parser/utils/ParseResult.hpp>

#include <tests/parser/tester_xml/src/utils.hpp>

namespace tester {

ParsingFunction make_function(const std::string_view s)
{
	if (s == "parse_arithmetic_expression") {
		return ale::parser::parse_arithmetic_expression;
	}
	if (s == "parse_assignation") {
		return ale::parser::parse_assignation;
	}
	if (s == "parse_boolean_expression") {
		return ale::parser::parse_boolean_expression;
	}
	if (s == "parse_declaration") {
		return ale::parser::parse_declaration;
	}
	if (s == "parse_if_else_statement") {
		return ale::parser::parse_if_else_statement;
	}
	if (s == "parse_instruction_block") {
		return ale::parser::parse_instruction_block;
	}
	if (s == "parse_program") {
		return ale::parser::parse_program;
	}
	if (s == "parse_sequence") {
		return ale::parser::parse_sequence;
	}
	if (s == "parse_sequence_nested") {
		return ale::parser::parse_sequence_nested;
	}
	if (s == "parse_variable_literal_subscripted") {
		return ale::parser::parse_variable_literal_subscripted;
	}
	if (s == "parse_variable_literal") {
		return ale::parser::parse_variable_literal;
	}
	if (s == "parse_variable_literal_types") {
		return ale::parser::parse_variable_literal_types;
	}
	if (s == "parse_while_loop_statement") {
		return ale::parser::parse_while_loop_statement;
	}

	std::println("Test format error");
	std::println("Unknown function '{}'.", s);

	return nullptr;
}

std::string parse_result_to_string(const ale::parser::ParseResult& res)
{
	if (ale::parser::result_is_end_of_program(res)) {
		return END_OF_PROGRAM;
	}
	if (ale::parser::result_is_match_error(res)) {
		return MATCH_ERROR;
	}
	if (ale::parser::result_is_matched_rule(res)) {
		return MATCHED_RULE;
	}
	if (ale::parser::result_is_unmatched_rule(res)) {
		return UNMATCHED_RULE;
	}
	return "??";
}

} // namespace tester
