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

#define CHECK_SIMPLE_VARIABLE_SEQUENCE(                                        \
	N, left_type, operator_type, right_type                                    \
)                                                                              \
	REQUIRE_NE(N, nullptr);                                                    \
	REQUIRE_EQ(N->get_left_child()->get_node_type(), left_type);               \
	REQUIRE(N->get_operator_type().has_value());                               \
	REQUIRE_EQ(*N->get_operator_type(), operator_type);                        \
	REQUIRE_EQ(N->get_right_child()->get_node_type(), right_type);
