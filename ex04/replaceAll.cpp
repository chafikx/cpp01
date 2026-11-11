#include "replaceAll.hpp"

std::string replaceAll(const std::string &content, const std::string &s1,
	const std::string &s2)
{
	if (s1.empty())
		return content;

	std::string				result;
	std::string::size_type	pos = 0;
	std::string::size_type	found;

	while ((found = content.find(s1, pos)) != std::string::npos)
	{
		result.append(content, pos, found - pos);
		result.append(s2);
		pos = found + s1.size();
	}
	result.append(content, pos, std::string::npos);
	return result;
}
