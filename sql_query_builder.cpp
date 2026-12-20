#include "sql_query_builder.h"

#include <cstddef>
#include <string>
#include <stdexcept>
#include <vector>
#include <utility>
namespace sql_query {
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumn(const std::string& column_name) {
        if (column_name.empty()) { return *this; }
        columns_.push_back(column_name);
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumns(const std::vector<std::string>& columns) noexcept {
        if (columns.empty()) { return *this; }
        for (const auto& column : columns) {
            if (!column.empty()) {
                columns_.push_back(column);
            }
        }
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddFrom(const std::string& table_name) {
        if (table_name.empty()) { return *this; }
        table_ = table_name;
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::string& condition_column_name, const std::string& condition_value) {
        if (condition_column_name.empty() || condition_value.empty()) { return *this; }
        std::pair<std::string, std::string> pair_cond_col_name_and_cond_val{ condition_column_name, condition_value };
        conditions_and_their_values_.push_back(pair_cond_col_name_and_cond_val);
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::map<std::string, std::string>& conditions_map) noexcept {
        if (conditions_map.empty()) { return *this; }
        for (const auto& cond_name_val : conditions_map) {
            if (cond_name_val.first.empty() || cond_name_val.second.empty()) { continue; }
            std::pair<std::string, std::string> pair_cond_col_name_and_cond_val{ cond_name_val.first, cond_name_val.second };
            conditions_and_their_values_.push_back(pair_cond_col_name_and_cond_val);
        }
        return *this;
    }
    std::string SqlSelectQueryBuilder::BuildQuery() const {
        std::string result;
        if (!columns_.empty()) {
            result.append("SELECT ");
        }
        else {
            result.append("SELECT * ");
        }

        std::string columns_str;
        
        for (std::size_t i = 0; i < columns_.size(); ++i) {
            if (i > 0) { columns_str.append(", "); }
            columns_str.append(columns_[i]);
        }

        result.append(columns_str);

        if (!table_.empty()) {
            result.append(" FROM ");
        }
        else { throw std::runtime_error("Empty table - invalid request"); }

        result.append(table_);


        if (!conditions_and_their_values_.empty()) {
            result.append(" WHERE ");
        }

        std::string conditions_str;
        for (std::size_t i = 0; i < conditions_and_their_values_.size(); ++i) {
            if (i > 0) { conditions_str.append(" AND "); }
            conditions_str.append(conditions_and_their_values_[i].first);
            conditions_str.append("=");
            conditions_str.append(conditions_and_their_values_[i].second);
        }
        result.append(conditions_str);
        result.append(";");
        return result;
    }
}