#include "opensky_client.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <cstdlib>
#include <chrono>

static size_t write_callback(void* contents, size_t size, size_t nmemb, std::string* output)
{
    size_t total = size * nmemb;
    output->append((char*)contents, total);
    return total;
}

// OAuth2 token cache — refreshed every 25 minutes (tokens expire after 30)
static std::string g_token;
static std::chrono::steady_clock::time_point g_token_fetched_at;
static constexpr int TOKEN_TTL_SECONDS = 1500;

static std::string fetch_oauth_token(const char* client_id, const char* client_secret)
{
    const std::string token_url =
        "https://auth.opensky-network.org/auth/realms/opensky-network/protocol/openid-connect/token";

    std::string body = "grant_type=client_credentials&client_id=";
    body += client_id;
    body += "&client_secret=";
    body += client_secret;

    CURL* curl = curl_easy_init();
    std::string response;

    if (curl)
    {
        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, "Content-Type: application/x-www-form-urlencoded");

        curl_easy_setopt(curl, CURLOPT_URL, token_url.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_perform(curl);
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }

    try
    {
        return nlohmann::json::parse(response).value("access_token", "");
    }
    catch (...) { return ""; }
}

static const std::string& get_token()
{
    const char* client_id     = std::getenv("OPENSKY_CLIENT_ID");
    const char* client_secret = std::getenv("OPENSKY_CLIENT_SECRET");

    if (!client_id || !client_secret) return g_token;

    auto now     = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - g_token_fetched_at).count();

    if (g_token.empty() || elapsed > TOKEN_TTL_SECONDS)
    {
        g_token = fetch_oauth_token(client_id, client_secret);
        g_token_fetched_at = now;

        if (g_token.empty())
            std::cerr << "Failed to fetch OpenSky OAuth2 token\n" << std::flush;
        else
            std::cout << "OpenSky token refreshed\n" << std::flush;
    }

    return g_token;
}

std::string fetch_raw_states()
{
    std::string url = "https://opensky-network.org/api/states/all?lamin=24&lamax=49&lomin=-125&lomax=-66";
    const std::string& token = get_token();

    CURL* curl = curl_easy_init();
    std::string response;

    if (curl)
    {
        struct curl_slist* headers = nullptr;
        if (!token.empty())
        {
            std::string auth = "Authorization: Bearer " + token;
            headers = curl_slist_append(headers, auth.c_str());
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        }

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_perform(curl);

        if (headers) curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }

    return response;
}

std::vector<Flight> fetch_flights()
{
    std::string raw = fetch_raw_states();

    if (raw.empty() || raw[0] != '{')
    {
        std::cerr << "Bad response from OpenSky, skipping\n" << std::flush;
        return {};
    }

    nlohmann::json data;
    try
    {
        data = nlohmann::json::parse(raw);
    }
    catch (const nlohmann::json::parse_error& e)
    {
        std::cerr << "JSON parse error: " << e.what() << "\n" << std::flush;
        return {};
    }

    if (data.contains("status") && data["status"] != 200)
    {
        std::cerr << "OpenSky error: " << data.value("message", "unknown") << "\n" << std::flush;
        return {};
    }

    if (!data.contains("states") || data["states"].is_null()) return {};

    std::vector<Flight> flights;

    for (auto& state : data["states"])
    {
        if (state[5].is_null() || state[6].is_null()) continue;

        Flight f;
        f.callsign = state[1].is_null() ? "" : state[1].get<std::string>();
        f.callsign.erase(f.callsign.find_last_not_of(' ') + 1);

        Coordinate pos;
        pos.longitude   = state[5].get<double>();
        pos.latitude    = state[6].get<double>();
        pos.altitude_ft = state[7].is_null() ? 0.0 : state[7].get<double>() * 3.28084;
        pos.timestamp   = state[3].is_null() ? 0.0 : state[3].get<double>();

        f.actual_path.push_back(pos);
        f.ground_speed_kts = state[9].is_null() ? 0.0 : state[9].get<double>() * 1.94384;
        f.heading_deg      = state[10].is_null() ? 0.0 : state[10].get<double>();
        f.deviation_nm     = 0.0;

        flights.push_back(f);
    }

    return flights;
}
