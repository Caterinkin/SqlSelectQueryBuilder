#include "sql_query_builder.h"
#include <stdexcept> // Добавлен этот include

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumn(const std::string& column) 
{
    columns_.push_back(column);
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddFrom(const std::string& table) 
{
    table_ = table;
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::string& column, const std::string& value) 
{
    where_conditions_[column] = value;
    return *this;
}

std::string SqlSelectQueryBuilder::BuildQuery() const 
{
    std::string query = "SELECT ";

    // Добавляем столбцы или * если столбцы не указаны
    if (columns_.empty())
    {
        query += "*";
    }
    else 
    {
        for (size_t i = 0; i < columns_.size(); ++i)
        {
            if (i != 0) 
            {
                query += ", ";
            }
            query += columns_[i];
        }
    }

    // Добавляем таблицу (обязательное поле)
    if (table_.empty()) 
    {
        throw std::runtime_error("Table name is not specified");
    }
    query += " FROM " + table_;

    // Добавляем условия WHERE если они есть
    if (!where_conditions_.empty())
    {
        query += " WHERE ";
        bool first = true;
        for (const auto& condition : where_conditions_)
        {
            if (!first)
            {
                query += " AND ";
            }
            query += condition.first + "=" + condition.second;
            first = false;
        }
    }

    query += ";";
    return query;
}