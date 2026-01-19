int main(){
	#include <iostream>
	#include <string>
	#include <vector>
	#include <curl/curl.h>
	#include <nlohmann/json.hpp>
	
			using json = nlohmann::json;
	
			class YoutubeV3 {
			public:
				struct Config {
					std::string apiKey;
					std::string channelName;
					std::string channelId;
					std::string broadcastId;
					std::string liveChatId;
					std::string nextPageToken;
					bool debug = false;
					bool autoAssignToConfig = true;
					bool preserveMessages = true;
					json messages = json::array();
				} config;
	
				YoutubeV3() {
					curl_global_init(CURL_GLOBAL_DEFAULT);
				}
	
				~YoutubeV3() {
					curl_global_cleanup();
				}
	
				void DebugPrint(const std::string& msg) {
					if (!config.debug) return;
					std::cout << "[DEBUG]: " << msg << std::endl;
				}
	
				std::string getChannelId(std::string apiKey = "", std::string handle = "") {
					if (apiKey.empty()) apiKey = config.apiKey;
					if (handle.empty()) handle = config.channelName;
	
					// Clean handle: remove @ and trim (simplified trim)
					if (!handle.empty() && handle[0] == '@') handle = handle.substr(1);
	
					std::string url = "https://www.googleapis.com/youtube/v3/channels?part=id&forHandle=" + handle + "&key=" + apiKey;
					
					std::string response = PerformGet(url);
					if (response.empty()) return "";
	
					try {
						json data = json::parse(response);
						if (data.contains("items") && !data["items"].empty()) {
							std::string id = data["items"][0]["id"];
							DebugPrint("Channel ID: " + id);
							if (config.autoAssignToConfig) config.channelId = id;
							return id;
						}
					} catch (json::parse_error& e) {
						std::cerr << "JSON Error: " << e.what() << std::endl;
					}
					return "";
				}
	
				json getLiveAndUpcoming(std::string apiKey = "", std::string channelId = "") {
					std::string _apiKey = apiKey.empty() ? config.apiKey : apiKey;
					std::string _channelId = channelId.empty() ? config.channelId : channelId;
					
					std::vector<std::string> statuses = {"live", "upcoming"};
					json allBroadcasts = json::array();
	
					for (const auto& status : statuses) {
						std::string url = "https://www.googleapis.com/youtube/v3/search?part=snippet&channelId=" + _channelId + 
										  "&type=video&eventType=" + status + "&maxResults=5&key=" + _apiKey;
						
						std::string response = PerformGet(url);
						try {
							json data = json::parse(response);
							if (data.contains("items")) {
								for (auto& item : data["items"]) {
									item["broadcastStatus"] = status;
									allBroadcasts.push_back(item);
								}
							}
						} catch (...) {
							DebugPrint("Error fetching " + status);
						}
					}
					return allBroadcasts;
				}
	
				std::string getLiveChatId(std::string apiKey = "", std::string videoId = "") {
					if (apiKey.empty()) apiKey = config.apiKey;
					if (videoId.empty()) videoId = config.broadcastId;
	
					std::string url = "https://www.googleapis.com/youtube/v3/videos?part=liveStreamingDetails&id=" + videoId + "&key=" + apiKey;
					
					std::string response = PerformGet(url);
					try {
						json data = json::parse(response);
						if (data.contains("items") && !data["items"].empty()) {
							std::string chatId = data["items"][0]["liveStreamingDetails"]["activeLiveChatId"];
							config.liveChatId = chatId;
							return chatId;
						}
					} catch (...) {}
					return "";
				}
	
				json getChatMessages(std::string chatId = "", std::string pageToken = "") {
					if (chatId.empty()) chatId = config.liveChatId;
					
					std::string url = "https://www.googleapis.com/youtube/v3/liveChat/messages?liveChatId=" + chatId + 
									  "&part=snippet,authorDetails&maxResults=200&key=" + config.apiKey;
					if (!pageToken.empty()) url += "&pageToken=" + pageToken;
	
					std::string response = PerformGet(url);
					try {
						json data = json::parse(response);
						if (data.contains("nextPageToken")) {
							config.nextPageToken = data["nextPageToken"];
						}
						if (config.preserveMessages && data.contains("items")) {
							for (auto& item : data["items"]) {
								config.messages.push_back(item);
							}
						}
						return data;
					} catch (...) {
						return json::object();
					}
				}
	
			private:
				// Helper function to handle libcurl requests
				static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
					((std::string*)userp)->append((char*)contents, size * nmemb);
					return size * nmemb;
				}
	
				std::string PerformGet(const std::string& url) {
					CURL* curl;
					CURLcode res;
					std::string readBuffer;
	
					curl = curl_easy_init();
					if (curl) {
						curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
						curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
						curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
						// YouTube API requires a User-Agent sometimes
						curl_easy_setopt(curl, CURLOPT_USERAGENT, "libcurl-agent/1.0");
						
						res = curl_easy_perform(curl);
						curl_easy_cleanup(curl);
	
						if (res != CURLE_OK) {
							std::cerr << "CURL Error: " << curl_easy_strerror(res) << std::endl;
							return "";
						}
					}
					return readBuffer;
				}
			};
}
