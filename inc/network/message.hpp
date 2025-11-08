#pragma once

#include <string>
#include <string_view>
#include "json.hpp"

namespace FEITENG
{
    using Json = nlohmann::json;

    class Message
    {
    public:
        explicit Message(const Json& data): data(data)
        { }

        explicit Message(Json&& data): data(std::move(data))
        { }

        static Message fromStr(std::string_view json_str)
        {
            return Message(Json::parse(json_str));
        }

        std::string toStr() const
        {
            return data.dump() + '\n';
        }

        const Json& getData() const
        {
            return data;
        }

        Json& getData()
        {
            return data;
        }

    private:
        Json data;
    };
} // namespace FEITENG
