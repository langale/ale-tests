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

#include <vector>
#include <array>

static constexpr std::string_view double_type = "double";
static constexpr std::string_view bool_type = "bool";
static constexpr std::string_view int_type = "int64";
static constexpr std::string_view uint_type = "uint64";
static constexpr std::string_view var_type = "var";
static constexpr std::string_view subvar_type = "subvar";
static constexpr std::string_view varseq_type = "varseq";

static constexpr std::array types_uint_2{uint_type, uint_type};
static constexpr std::array types_uint_3{uint_type, uint_type, uint_type};
static constexpr std::array types_uint_4{
	uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_5{
	uint_type, uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_6{
	uint_type, uint_type, uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_7{
	uint_type, uint_type, uint_type, uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_8{
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type
};
static constexpr std::array types_uint_9{
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type
};
static constexpr std::array types_uint_10{
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type
};

static constexpr std::array types_bool_2{bool_type, bool_type};
static constexpr std::array types_bool_3{bool_type, bool_type, bool_type};
static constexpr std::array types_bool_4{
	bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_5{
	bool_type, bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_6{
	bool_type, bool_type, bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_7{
	bool_type, bool_type, bool_type, bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_8{
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type
};
static constexpr std::array types_bool_9{
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type
};
static constexpr std::array types_bool_10{
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type
};

static constexpr std::array types_var_2{var_type, var_type};
static constexpr std::array types_var_3{var_type, var_type, var_type};
static constexpr std::array types_var_4{var_type, var_type, var_type, var_type};
static constexpr std::array types_var_5{
	var_type, var_type, var_type, var_type, var_type
};

static constexpr std::array types_subvar_2{subvar_type, subvar_type};
static constexpr std::array types_subvar_3{
	subvar_type, subvar_type, subvar_type
};
static constexpr std::array types_subvar_4{
	subvar_type, subvar_type, subvar_type, subvar_type
};
static constexpr std::array types_subvar_5{
	subvar_type, subvar_type, subvar_type, subvar_type, subvar_type
};

using StringVec = std::vector<std::string_view>;
using BoolVec = std::vector<bool>;
using IntVec = std::vector<int64_t>;
