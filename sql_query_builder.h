#pragma once

#include <map>
#include <string>
#include <vector>
#include <utility>

namespace sql_query {
	class SqlSelectQueryBuilder {
	public:
		SqlSelectQueryBuilder() = default;
		~SqlSelectQueryBuilder() = default;
		SqlSelectQueryBuilder& AddColumn(const std::string& column_name);
		SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept;
		SqlSelectQueryBuilder& AddFrom(const std::string& table_name);
		SqlSelectQueryBuilder& AddWhere(const std::string& condition_column_name, const std::string& condition_value);
		SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& conditions_map) noexcept;
		std::string BuildQuery() const;
	private:
		std::vector<std::string> columns_;
		std::string table_ = {};
		std::vector<std::pair<std::string, std::string>> conditions_and_their_values_;
	};
	
}