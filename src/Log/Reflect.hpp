#pragma once

#if defined(__cpp_lib_reflection)

#include <format>
#include <meta>
#include <string_view>

#include "Log.hpp"

/**
 * @brief std::formatter base for reflected non-static data members
 *
 * When AllMembers is false, prints only the public non-static data
 * members accessible from the current context. When AllMembers is
 * true, prints every non-static data member regardless of access
 * (public, protected, private). The output is "TypeName{.member=value, ...}".
 *
 * @tparam AllMembers Whether to include private and protected members
 */

template <bool AllMembers = false>
struct MemberFormatter
{
	constexpr auto parse(auto& ctx)
	{
		return ctx.begin();
	}

	template <typename T>
	auto format(const T& object, auto& ctx) const
	{
		auto out = ctx.out();

		constexpr std::string_view typeName =
		std::meta::has_identifier(^^T) ? std::meta::identifier_of(^^T) : "(unnamed-type)";

		out = std::format_to(out, "struct {}\n{{", typeName);

		constexpr auto access =
		AllMembers ? std::meta::access_context::unchecked() : std::meta::access_context::current();

		template for (constexpr auto member :
		std::define_static_array(std::meta::nonstatic_data_members_of(^^T, access)))
		{
			constexpr std::string_view memberName =
			std::meta::has_identifier(member) ? std::meta::identifier_of(member) : "(unnamed-member)";

			constexpr std::string_view memberType = std::meta::display_string_of(std::meta::type_of(member));

			out = std::format_to(out, "\n\t{} {} = {};", memberType, memberName, CheckOperator(object.[:member:]));
		}

		return std::format_to(out, "\n}}");
	}
};

/**
 * @brief Specializes std::formatter to print only public data members
 */

#define REFLECT_PUBLIC_FORMATTER(Type)                                                                                 \
	template <>                                                                                                        \
	struct std::formatter<Type> : MemberFormatter<false>                                                               \
	{                                                                                                                  \
	};

/**
 * @brief Specializes std::formatter to print all data members (public and private)
 */

#define REFLECT_ALL_FORMATTER(Type)                                                                                    \
	template <>                                                                                                        \
	struct std::formatter<Type> : MemberFormatter<true>                                                                \
	{                                                                                                                  \
	};

#else // __cpp_lib_reflection

#define REFLECT_PUBLIC_FORMATTER(Type)
#define REFLECT_ALL_FORMATTER(Type)

#endif // __cpp_lib_reflection