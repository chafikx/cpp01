#ifndef REPLACEALL_HPP
# define REPLACEALL_HPP

# include <string>

// Returns a copy of content where every non-overlapping occurrence of s1,
// scanned left to right, is replaced by s2. The result is never rescanned.
// An empty s1 matches nowhere: content is returned unchanged.
std::string replaceAll(const std::string &content, const std::string &s1,
	const std::string &s2);

#endif
