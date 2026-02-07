/**
 * @file      main.cpp
 * @brief     程序入口文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-07 16:35:39
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#include <iostream>

#include "hs_json.hpp"

/**
 * @brief 程序入口
 *
 * @param[in] argc: 参数个数
 * @param[in] argv: 参数列表
 *
 * @return 成功: 0
 * @return 失败: 其它
 */
int main(int argc, char *argv[])
{
    std::string json_str = R"({
        "name": "huenrong",
        "num": 65535,
        "enabled": true,
        "extraObject":
        {
            "key2": 2,
            "key1": "value1"
        },
        "extraArray1":
        [
            {
                "key1": "value1"
            },
            {
                "key2": 2
            }
        ],
        "extraArray2":
        [
            "value1",
            2,
            true,
            1.5
        ]
    })";

    nlohmann::json test_object;
    if ((hs_json::parse(json_str, test_object) != 0) || (!test_object.is_object()))
    {
        std::cout << "json_str is not object. json_str: " << json_str << std::endl;

        return -1;
    }
    std::cout << "test_object: " << test_object.dump(4) << std::endl;

    nlohmann::ordered_json ordered_test_object;
    if ((hs_json::parse(json_str, ordered_test_object) != 0) || (!ordered_test_object.is_object()))
    {
        std::cout << "json_str is not object. json_str: " << json_str << std::endl;

        return -1;
    }
    std::cout << "ordered_test_object: " << ordered_test_object.dump(4) << std::endl;

    // 获取json对象中的值
    std::string name = "";
    if (hs_json::get_value(test_object, "name", name) != 0)
    {
        std::cout << "get name failed" << std::endl;
    }
    else
    {
        std::cout << "name: " << name << std::endl;
    }

    // 注意这里 JSON 中的数值大于 255，会截断为 uint8_t
    uint8_t num = 0;
    if (hs_json::get_value(test_object, "num", num) != 0)
    {
        std::cout << "get num failed" << std::endl;
    }
    else
    {
        std::cout << "num: " << static_cast<int>(num) << std::endl;
    }

    bool enabled = false;
    if (hs_json::get_value(test_object, "enabled", enabled) != 0)
    {
        std::cout << "get enabled failed" << std::endl;
    }
    else
    {
        std::cout << "enabled: " << enabled << std::endl;
    }

    // 尝试获取不存在的key
    std::string description = "";
    if (hs_json::get_value(test_object, "description", description) != 0)
    {
        std::cout << "get description failed" << std::endl;
    }
    else
    {
        std::cout << "description: " << description << std::endl;
    }

    // 获取嵌套的object, 以字典序存储
    nlohmann::json extra_object;
    if ((hs_json::get_value(test_object, "extraObject", extra_object) != 0) || (!extra_object.is_object()))
    {
        std::cout << "extraObject is not object. type: " << extra_object.type_name()
                  << ", extra_object: " << extra_object.dump(4) << ", json_str: " << json_str << std::endl;

        return -1;
    }
    std::cout << "extraObject: " << extra_object.dump(4) << std::endl;

    // 遍历object
    // 这里会先遍历到key1, 再遍历到key2
    for (const auto &[key, value] : extra_object.items())
    {
        if (value.is_string())
        {
            // 使用get获取value
            std::cout << "extraObject item. key: " << key << ", value: " << value.get<std::string>() << std::endl;
        }
        else if (value.is_number_integer())
        {
            // 使用get获取value
            std::cout << "extraObject item. key: " << key << ", value: " << value.get<int>() << std::endl;
        }
    }

    // 获取嵌套的object, 按照插入顺序存储
    nlohmann::ordered_json ordered_extra_object;
    if ((hs_json::get_value(ordered_test_object, "extraObject", ordered_extra_object) != 0) ||
        (!ordered_extra_object.is_object()))
    {
        std::cout << "extraObject is not object. json_str: " << json_str << std::endl;

        return -1;
    }
    std::cout << "ordered extraObject: " << ordered_extra_object.dump(4) << std::endl;

    // 遍历object
    // 这里会先遍历到key2, 再遍历到key1
    for (const auto &[key, value] : ordered_extra_object.items())
    {
        if (value.is_string())
        {
            // 使用get获取value
            std::cout << "extraObject item. key: " << key << ", value: " << value.get<std::string>() << std::endl;
        }
        else if (value.is_number_integer())
        {
            // 使用get获取value
            std::cout << "extraObject item. key: " << key << ", value: " << value.get<int>() << std::endl;
        }
    }

    // 获取嵌套的array
    // array本身就是保持插入顺序的, 无须使用nlohmann::ordered_json
    nlohmann::json extra_array1;
    if ((hs_json::get_value(test_object, "extraArray1", extra_array1) != 0) || (!extra_array1.is_array()))
    {
        std::cout << "extraArray1 is not array. json_str: " << json_str << std::endl;

        return -1;
    }
    std::cout << "extraArray1: " << extra_array1.dump(4) << std::endl;

    // 遍历array
    for (const auto &extra_array1_item : extra_array1)
    {
        if (!extra_array1_item.is_object())
        {
            std::cout << "extraArray1 item is not object. json_str: " << json_str << std::endl;

            return -1;
        }

        std::cout << "extraArray1 item: " << extra_array1_item.dump(4) << std::endl;
    }

    // 获取嵌套的array
    nlohmann::json extra_array2;
    if ((hs_json::get_value(test_object, "extraArray2", extra_array2) != 0) || (!extra_array2.is_array()))
    {
        std::cout << "extraArray2 is not array. json_str: " << json_str << std::endl;

        return -1;
    }
    std::cout << "extraArray2: " << extra_array2.dump(4) << std::endl;

    // 遍历array
    for (const auto &extra_array2_item : extra_array2)
    {
        if (extra_array2_item.is_number_integer())
        {
            std::cout << "extraArray2 item is number_integer: " << extra_array2_item.get<int>() << std::endl;
        }
        else if (extra_array2_item.is_string())
        {
            std::cout << "extraArray2 item is string: " << extra_array2_item.get<std::string>() << std::endl;
        }
        else if (extra_array2_item.is_boolean())
        {
            std::cout << "extraArray2 item is boolean: " << extra_array2_item.get<bool>() << std::endl;
        }
        else
        {
            std::cout << "extraArray2 item is unknow type. type: " << extra_array2_item.type_name()
                      << ", extraArray2 item: " << extra_array2_item.dump() << std::endl;
        }
    }

    return 0;
}
