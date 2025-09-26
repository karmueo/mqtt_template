#include <cstdlib>
#include <cstring>
#include <iostream>
#include <mosquitto.h>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;

class MQTTClient
{
  private:
    struct mosquitto *mosq;
    const char       *host;
    int               port;
    int               keepalive;

  public:
    MQTTClient(const char *host = "localhost", int port = 1883,
               int keepalive = 60)
        : host(host), port(port), keepalive(keepalive), mosq(nullptr)
    {
        mosquitto_lib_init();
        mosq = mosquitto_new(nullptr, true, nullptr);
        if (!mosq)
        {
            throw std::runtime_error("Failed to create Mosquitto instance");
        }
    }

    ~MQTTClient()
    {
        if (mosq)
        {
            mosquitto_destroy(mosq);
        }
        mosquitto_lib_cleanup();
    }

    bool connect()
    {
        int rc = mosquitto_connect(mosq, host, port, keepalive);
        if (rc != MOSQ_ERR_SUCCESS)
        {
            std::cerr << "Failed to connect to broker: "
                      << mosquitto_strerror(rc) << std::endl;
            return false;
        }
        std::cout << "Connected to MQTT broker at " << host << ":" << port
                  << std::endl;
        return true;
    }

    bool publish_json(const char *topic, const json &data, int qos = 1)
    {
        std::string payload = data.dump();
        int         rc = mosquitto_publish(mosq, nullptr, topic, payload.size(),
                                           payload.c_str(), qos, false);
        if (rc != MOSQ_ERR_SUCCESS)
        {
            std::cerr << "Failed to publish message: " << mosquitto_strerror(rc)
                      << std::endl;
            return false;
        }
        std::cout << "Published JSON message to topic '" << topic
                  << "': " << payload << std::endl;
        return true;
    }

    void disconnect()
    {
        mosquitto_disconnect(mosq);
        std::cout << "Disconnected from broker" << std::endl;
    }
};

void print_help()
{
    std::cout << "\n=== MQTT JSON Client Commands ===" << std::endl;
    std::cout << "s - Send start-recording command" << std::endl;
    std::cout << "e - Send stop-recording command" << std::endl;
    std::cout << "h - Show this help message" << std::endl;
    std::cout << "q - Quit the program" << std::endl;
    std::cout << "==================================" << std::endl;
}

int main()
{
    try
    {
        // 创建 MQTT 客户端
        MQTTClient client("localhost", 1883);

        // 连接到 broker
        if (!client.connect())
        {
            return 1;
        }

        std::cout << "MQTT JSON Client started. Type 'h' for help." << std::endl;

        std::string input;
        while (true)
        {
            std::cout << "\nEnter command (s/e/h/q): ";
            std::getline(std::cin, input);

            if (input == "q")
            {
                std::cout << "Exiting program..." << std::endl;
                break;
            }
            else if (input == "h")
            {
                print_help();
            }
            else if (input == "s")
            {
                // 创建开始录音的 JSON 数据
                json command_data = {
                    {"command", "start-recording"},
                    {"start", "2020-09-25T9:00:00.000+08:00"},
                    {"end", "2020-09-25T10:00:00.000+08:00"},
                    {"sensor", {
                        {"id", "0"}
                    }}
                };

                // 发布 JSON 消息到 command 主题
                if (client.publish_json("command", command_data))
                {
                    std::cout << "Start-recording command sent successfully!" << std::endl;
                }
            }
            else if (input == "e")
            {
                // 创建停止录音的 JSON 数据
                json command_data = {
                    {"command", "stop-recording"},
                    {"start", "2020-09-25T9:00:00.000+08:00"},
                    {"end", "2020-09-25T10:00:00.000+08:00"},
                    {"sensor", {
                        {"id", "0"}
                    }}
                };

                // 发布 JSON 消息到 command 主题
                if (client.publish_json("command", command_data))
                {
                    std::cout << "Stop-recording command sent successfully!" << std::endl;
                }
            }
            else
            {
                std::cout << "Unknown command. Type 'h' for help." << std::endl;
            }
        }

        // 断开连接
        client.disconnect();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}