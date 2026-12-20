#pragma once
// Self-contained SHA-256 and a small JSON reader/writer for portable map
// packages. No engine or Win32 API, so the unit tests compile it alone.
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace vrv { namespace portable {

class Sha256
{
public:
	Sha256() { Reset(); }
	void Reset()
	{
		state_[0] = 0x6a09e667u; state_[1] = 0xbb67ae85u; state_[2] = 0x3c6ef372u; state_[3] = 0xa54ff53au;
		state_[4] = 0x510e527fu; state_[5] = 0x9b05688cu; state_[6] = 0x1f83d9abu; state_[7] = 0x5be0cd19u;
		bits_ = 0; used_ = 0;
	}
	void Update(const void *data, size_t size)
	{
		const unsigned char *p = static_cast<const unsigned char *>(data);
		bits_ += static_cast<std::uint64_t>(size) * 8u;
		while(size)
		{
			const size_t take = (size < 64u - used_) ? size : 64u - used_;
			std::memcpy(block_ + used_, p, take);
			used_ += take; p += take; size -= take;
			if(used_ == 64u) { Block(block_); used_ = 0; }
		}
	}
	std::string Finish()
	{
		const std::uint64_t bits = bits_;
		unsigned char pad[128] = { 0x80 };
		const size_t padLen = (used_ < 56u) ? (56u - used_) : (120u - used_);
		Update(pad, padLen);
		unsigned char length[8];
		for(int i = 0; i < 8; ++i) length[i] = static_cast<unsigned char>(bits >> (56 - 8 * i));
		// Update() would add the length to bits_, use the block compressor directly.
		std::memcpy(block_ + used_, length, 8);
		Block(block_);
		static const char hex[] = "0123456789abcdef";
		std::string out;
		out.reserve(64);
		for(int i = 0; i < 8; ++i)
			for(int b = 3; b >= 0; --b)
			{
				const unsigned char v = static_cast<unsigned char>(state_[i] >> (b * 8));
				out.push_back(hex[v >> 4]);
				out.push_back(hex[v & 15]);
			}
		return out;
	}
private:
	void Block(const unsigned char *p)
	{
		static const std::uint32_t k[64] = {
			0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
			0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
			0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
			0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
			0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
			0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
			0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
			0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u };
		std::uint32_t w[64];
		for(int i = 0; i < 16; ++i)
			w[i] = (static_cast<std::uint32_t>(p[i * 4]) << 24) | (static_cast<std::uint32_t>(p[i * 4 + 1]) << 16) |
				(static_cast<std::uint32_t>(p[i * 4 + 2]) << 8) | p[i * 4 + 3];
		for(int i = 16; i < 64; ++i)
		{
			const std::uint32_t s0 = (w[i - 15] >> 7 | w[i - 15] << 25) ^ (w[i - 15] >> 18 | w[i - 15] << 14) ^ (w[i - 15] >> 3);
			const std::uint32_t s1 = (w[i - 2] >> 17 | w[i - 2] << 15) ^ (w[i - 2] >> 19 | w[i - 2] << 13) ^ (w[i - 2] >> 10);
			w[i] = w[i - 16] + s0 + w[i - 7] + s1;
		}
		std::uint32_t a = state_[0], b = state_[1], c = state_[2], d = state_[3], e = state_[4], f = state_[5], g = state_[6], h = state_[7];
		for(int i = 0; i < 64; ++i)
		{
			const std::uint32_t S1 = (e >> 6 | e << 26) ^ (e >> 11 | e << 21) ^ (e >> 25 | e << 7);
			const std::uint32_t ch = (e & f) ^ (~e & g);
			const std::uint32_t t1 = h + S1 + ch + k[i] + w[i];
			const std::uint32_t S0 = (a >> 2 | a << 30) ^ (a >> 13 | a << 19) ^ (a >> 22 | a << 10);
			const std::uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
			const std::uint32_t t2 = S0 + maj;
			h = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
		}
		state_[0] += a; state_[1] += b; state_[2] += c; state_[3] += d; state_[4] += e; state_[5] += f; state_[6] += g; state_[7] += h;
	}
	std::uint32_t state_[8];
	std::uint64_t bits_;
	unsigned char block_[64];
	size_t used_;
};

inline std::string Sha256Hex(const std::string &data)
{
	Sha256 h;
	h.Update(data.data(), data.size());
	return h.Finish();
}

class Json
{
public:
	enum class Kind { Null, Bool, Number, String, Array, Object };
	Json() : kind_(Kind::Null) {}
	static Json Null() { return Json(); }
	static Json Bool(bool v) { Json j; j.kind_ = Kind::Bool; j.bool_ = v; return j; }
	static Json Number(long long v) { Json j; j.kind_ = Kind::Number; j.number_ = v; return j; }
	static Json String(const std::string &v) { Json j; j.kind_ = Kind::String; j.string_ = v; return j; }
	static Json Array() { Json j; j.kind_ = Kind::Array; return j; }
	static Json Object() { Json j; j.kind_ = Kind::Object; return j; }
	Kind GetKind() const { return kind_; }
	bool IsNull() const { return kind_ == Kind::Null; }
	bool IsBool() const { return kind_ == Kind::Bool; }
	bool IsNumber() const { return kind_ == Kind::Number; }
	bool IsString() const { return kind_ == Kind::String; }
	bool IsArray() const { return kind_ == Kind::Array; }
	bool IsObject() const { return kind_ == Kind::Object; }
	bool AsBool(bool fallback = false) const { return kind_ == Kind::Bool ? bool_ : fallback; }
	long long AsNumber(long long fallback = 0) const { return kind_ == Kind::Number ? number_ : fallback; }
	const std::string &AsString() const { return string_; }
	const std::vector<Json> &Items() const { return array_; }
	const std::vector<std::pair<std::string, Json>> &Members() const { return object_; }
	void Push(Json value) { if(kind_ == Kind::Array) array_.push_back(std::move(value)); }
	Json &Set(const std::string &key, Json value)
	{
		if(kind_ != Kind::Object) { kind_ = Kind::Object; object_.clear(); }
		for(auto &item : object_) if(item.first == key) { item.second = std::move(value); return item.second; }
		object_.emplace_back(key, std::move(value));
		return object_.back().second;
	}
	const Json *Find(const std::string &key) const
	{
		if(kind_ != Kind::Object) return nullptr;
		for(const auto &item : object_) if(item.first == key) return &item.second;
		return nullptr;
	}
	std::string Str(const std::string &key, const std::string &fallback = std::string()) const
	{
		const Json *v = Find(key);
		return v && v->IsString() ? v->AsString() : fallback;
	}
	long long Num(const std::string &key, long long fallback = 0) const
	{
		const Json *v = Find(key);
		return v && v->IsNumber() ? v->AsNumber() : fallback;
	}
	bool Flag(const std::string &key, bool fallback = false) const
	{
		const Json *v = Find(key);
		return v && v->IsBool() ? v->AsBool() : fallback;
	}
	const Json *At(size_t i) const { return i < Items().size() ? &Items()[i] : nullptr; }
	static std::string Escape(const std::string &text)
	{
		static const char hex[] = "0123456789abcdef";
		std::string out = "\"";
		auto U = [&](unsigned cp, int digits) {
			out += "\\u";
			for(int shift = (digits - 1) * 4; shift >= 0; shift -= 4) out.push_back(hex[(cp >> shift) & 15]);
		};
		for(size_t i = 0; i < text.size();)
		{
			const unsigned char c = static_cast<unsigned char>(text[i]);
			unsigned cp = c; size_t len = 1;
			if(c >= 0x80)
			{
				if((c & 0xE0) == 0xC0 && i + 1 < text.size())
				{ cp = ((c & 0x1F) << 6) | (static_cast<unsigned char>(text[i + 1]) & 0x3F); len = 2; }
				else if((c & 0xF0) == 0xE0 && i + 2 < text.size())
				{ cp = ((c & 0x0F) << 12) | ((static_cast<unsigned char>(text[i + 1]) & 0x3F) << 6) | (static_cast<unsigned char>(text[i + 2]) & 0x3F); len = 3; }
				else if((c & 0xF8) == 0xF0 && i + 3 < text.size())
				{ cp = ((c & 0x07) << 18) | ((static_cast<unsigned char>(text[i + 1]) & 0x3F) << 12) | ((static_cast<unsigned char>(text[i + 2]) & 0x3F) << 6) | (static_cast<unsigned char>(text[i + 3]) & 0x3F); len = 4; }
				else { cp = 0xFFFD; len = 1; }
				bool valid = true;
				for(size_t k = 1; k < len; ++k) if((static_cast<unsigned char>(text[i + k]) & 0xC0) != 0x80) valid = false;
				if(!valid) { cp = 0xFFFD; len = 1; }
			}
			switch(cp)
			{
			case '"': out += "\\\""; break;
			case '\\': out += "\\\\"; break;
			case '\b': out += "\\b"; break;
			case '\f': out += "\\f"; break;
			case '\n': out += "\\n"; break;
			case '\r': out += "\\r"; break;
			case '\t': out += "\\t"; break;
			default:
				if(cp >= 0x20 && cp <= 0x7e) out.push_back(static_cast<char>(cp));
				else if(cp <= 0xFFFF) U(cp, 4);
				else
				{
					cp -= 0x10000;
					U(0xD800 | (cp >> 10), 4);
					U(0xDC00 | (cp & 0x3FF), 4);
				}
			}
			i += len;
		}
		out.push_back('"');
		return out;
	}
	std::string Dump() const
	{
		std::string out;
		Write(out, 0);
		out.push_back('\n');
		return out;
	}
	static bool Parse(const std::string &text, Json &out, std::string &error);
private:
	void Write(std::string &out, int depth) const
	{
		switch(kind_)
		{
		case Kind::Null: out += "null"; break;
		case Kind::Bool: out += bool_ ? "true" : "false"; break;
		case Kind::Number: out += std::to_string(number_); break;
		case Kind::String: out += Escape(string_); break;
		case Kind::Array:
			if(array_.empty()) { out += "[]"; break; }
			out += "[\n";
			for(size_t i = 0; i < array_.size(); ++i)
			{
				Indent(out, depth + 1);
				array_[i].Write(out, depth + 1);
				if(i + 1 < array_.size()) out += ",";
				out += "\n";
			}
			Indent(out, depth);
			out += "]";
			break;
		case Kind::Object:
			if(object_.empty()) { out += "{}"; break; }
			out += "{\n";
			for(size_t i = 0; i < object_.size(); ++i)
			{
				Indent(out, depth + 1);
				out += Escape(object_[i].first);
				out += ": ";
				object_[i].second.Write(out, depth + 1);
				if(i + 1 < object_.size()) out += ",";
				out += "\n";
			}
			Indent(out, depth);
			out += "}";
			break;
		}
	}
	static void Indent(std::string &out, int depth)
	{
		for(int i = 0; i < depth; ++i) out += "  ";
	}
	Kind kind_;
	bool bool_ = false;
	long long number_ = 0;
	std::string string_;
	std::vector<Json> array_;
	std::vector<std::pair<std::string, Json>> object_;
};

namespace jsonparse {
inline void SkipWs(const std::string &t, size_t &i) { while(i < t.size() && (t[i] == ' ' || t[i] == '\t' || t[i] == '\r' || t[i] == '\n')) ++i; }
inline void Utf8(std::string &out, unsigned cp)
{
	if(cp < 0x80) out.push_back(static_cast<char>(cp));
	else if(cp < 0x800) { out.push_back(static_cast<char>(0xc0 | (cp >> 6))); out.push_back(static_cast<char>(0x80 | (cp & 0x3f))); }
	else { out.push_back(static_cast<char>(0xe0 | (cp >> 12))); out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3f))); out.push_back(static_cast<char>(0x80 | (cp & 0x3f))); }
}
inline bool String(const std::string &t, size_t &i, std::string &out, std::string &error)
{
	if(i >= t.size() || t[i] != '"') { error = "expected string"; return false; }
	++i; out.clear();
	while(i < t.size())
	{
		const char c = t[i++];
		if(c == '"') return true;
		if(c == '\\')
		{
			if(i >= t.size()) break;
			const char e = t[i++];
			switch(e)
			{
			case '"': out.push_back('"'); break;
			case '\\': out.push_back('\\'); break;
			case '/': out.push_back('/'); break;
			case 'b': out.push_back('\b'); break;
			case 'f': out.push_back('\f'); break;
			case 'n': out.push_back('\n'); break;
			case 'r': out.push_back('\r'); break;
			case 't': out.push_back('\t'); break;
			case 'u':
			{
				if(i + 4 > t.size()) { error = "short unicode escape"; return false; }
				unsigned cp = 0;
				for(int k = 0; k < 4; ++k)
				{
					const char h = t[i++];
					cp <<= 4;
					if(h >= '0' && h <= '9') cp |= static_cast<unsigned>(h - '0');
					else if(h >= 'a' && h <= 'f') cp |= static_cast<unsigned>(h - 'a' + 10);
					else if(h >= 'A' && h <= 'F') cp |= static_cast<unsigned>(h - 'A' + 10);
					else { error = "bad unicode escape"; return false; }
				}
				if(cp >= 0xD800 && cp <= 0xDBFF && i + 6 <= t.size() && t[i] == '\\' && t[i + 1] == 'u')
				{
					unsigned low = 0; bool ok = true;
					for(int k = 0; k < 4; ++k)
					{
						const char h = t[i + 2 + k];
						low <<= 4;
						if(h >= '0' && h <= '9') low |= static_cast<unsigned>(h - '0');
						else if(h >= 'a' && h <= 'f') low |= static_cast<unsigned>(h - 'a' + 10);
						else if(h >= 'A' && h <= 'F') low |= static_cast<unsigned>(h - 'A' + 10);
						else { ok = false; break; }
					}
					if(ok && low >= 0xDC00 && low <= 0xDFFF) { cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00); i += 6; }
				}
				Utf8(out, cp);
				break;
			}
			default: error = "bad escape"; return false;
			}
		}
		else out.push_back(c);
	}
	error = "unterminated string"; return false;
}
inline bool Value(const std::string &t, size_t &i, Json &out, std::string &error, int depth = 0);
inline bool Array(const std::string &t, size_t &i, Json &out, std::string &error, int depth)
{
	out = Json::Array(); ++i; SkipWs(t, i);
	if(i < t.size() && t[i] == ']') { ++i; return true; }
	for(;;)
	{
		SkipWs(t, i);
		Json v;
		if(!Value(t, i, v, error, depth + 1)) return false;
		out.Push(std::move(v));
		SkipWs(t, i);
		if(i >= t.size()) { error = "unterminated array"; return false; }
		if(t[i] == ',') { ++i; continue; }
		if(t[i] == ']') { ++i; return true; }
		error = "expected , or ]"; return false;
	}
}
inline bool ObjectGet(const std::string &t, size_t &i, Json &out, std::string &error, int depth)
{
	out = Json::Object(); ++i; SkipWs(t, i);
	if(i < t.size() && t[i] == '}') { ++i; return true; }
	for(;;)
	{
		SkipWs(t, i);
		std::string key;
		if(!String(t, i, key, error)) return false;
		SkipWs(t, i);
		if(i >= t.size() || t[i] != ':') { error = "expected :"; return false; }
		++i; SkipWs(t, i);
		Json v;
		if(!Value(t, i, v, error, depth + 1)) return false;
		out.Set(key, std::move(v));
		SkipWs(t, i);
		if(i >= t.size()) { error = "unterminated object"; return false; }
		if(t[i] == ',') { ++i; continue; }
		if(t[i] == '}') { ++i; return true; }
		error = "expected , or }"; return false;
	}
}
inline bool Value(const std::string &t, size_t &i, Json &out, std::string &error, int depth)
{
	if(depth > 64) { error = "nesting too deep"; return false; }
	SkipWs(t, i);
	if(i >= t.size()) { error = "unexpected end"; return false; }
	const char c = t[i];
	if(c == '"') { std::string s; if(!String(t, i, s, error)) return false; out = Json::String(s); return true; }
	if(c == '{') return ObjectGet(t, i, out, error, depth);
	if(c == '[') return Array(t, i, out, error, depth);
	if(c == 't' && t.compare(i, 4, "true") == 0) { i += 4; out = Json::Bool(true); return true; }
	if(c == 'f' && t.compare(i, 5, "false") == 0) { i += 5; out = Json::Bool(false); return true; }
	if(c == 'n' && t.compare(i, 4, "null") == 0) { i += 4; out = Json::Null(); return true; }
	if(c == '-' || (c >= '0' && c <= '9'))
	{
		size_t start = i;
		if(t[i] == '-') ++i;
		while(i < t.size() && t[i] >= '0' && t[i] <= '9') ++i;
		if(i < t.size() && t[i] == '.') { ++i; while(i < t.size() && t[i] >= '0' && t[i] <= '9') ++i; }
		if(i < t.size() && (t[i] == 'e' || t[i] == 'E')) { ++i; if(i < t.size() && (t[i] == '+' || t[i] == '-')) ++i; while(i < t.size() && t[i] >= '0' && t[i] <= '9') ++i; }
		const std::string number = t.substr(start, i - start);
		char *end = nullptr;
		errno = 0;
		const double parsed = std::strtod(number.c_str(), &end);
		if(end == number.c_str() || *end != '\0' || !std::isfinite(parsed)) { error = "bad number"; return false; }
		out = Json::Number(static_cast<long long>(parsed));
		return true;
	}
	error = "unexpected character"; return false;
}
}

inline bool Json::Parse(const std::string &text, Json &out, std::string &error)
{
	size_t i = 0;
	if(!jsonparse::Value(text, i, out, error)) return false;
	jsonparse::SkipWs(text, i);
	if(i != text.size()) { error = "trailing characters"; return false; }
	return true;
}

} }
