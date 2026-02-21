#include "../../include/io/csv_loader.h"

#include <fstream>
#include <sstream>
#include <iostream>

namespace astro
{

    std::vector<StarRecord> CSVLoader::load(const std::string &path)
    {
        std::vector<StarRecord> out;
        std::ifstream ifs(path);
        if (!ifs)
        {
            std::cerr << "Failed to open CSV: " << path << '\n';
            return out;
        }

        std::string line;
        // optional header detection: read first line separately so we can
        // inspect column names and adapt to common formats.
        if (!std::getline(ifs, line))
            return out;
        std::vector<std::string> cols;
        {
            std::istringstream ss(line);
            std::string tok;
            while (std::getline(ss, tok, ','))
                cols.push_back(tok);
        }
        bool has_header = false;
        for (auto &c : cols)
        {
            // if any column contains letters, treat as header
            for (char ch : c)
                if (std::isalpha((unsigned char)ch))
                {
                    has_header = true;
                    break;
                }
            if (has_header)
                break;
        }
        bool gaia_style = false;
        if (has_header)
        {
            // detect ra/dec/parallax format
            for (auto &c : cols)
            {
                std::string lc = c;
                for (auto &ch : lc)
                    ch = std::tolower(ch);
                if (lc == "ra")
                    gaia_style = true;
            }
        }
        auto colcount = cols.size();
        // if header, continue reading from next line; otherwise reuse first line data
        auto strip = [](std::string s)
        {
            // remove surrounding whitespace and quotes
            while (!s.empty() && (s.front() == '"' || std::isspace((unsigned char)s.front())))
                s.erase(s.begin());
            while (!s.empty() && (s.back() == '"' || std::isspace((unsigned char)s.back())))
                s.pop_back();
            return s;
        };

        // Column mapping for HYG-style headers
        int xcol = -1, ycol = -1, zcol = -1, magcol = -1, idcol = -1;
        if (has_header) {
            for (size_t i = 0; i < cols.size(); ++i) {
                std::string lc = strip(cols[i]);
                for (auto &ch : lc) ch = std::tolower(ch);
                if (lc == "x") xcol = (int)i;
                if (lc == "y") ycol = (int)i;
                if (lc == "z") zcol = (int)i;
                if (lc == "mag" || lc == "absmag") magcol = (int)i;
                if (lc == "id" || lc == "hip" || lc == "proper") idcol = (int)i;
            }
        }

        auto process_line = [&](const std::string &ln)
        {
            std::istringstream ss(ln);
            std::string token;
            std::vector<std::string> values;
            while (std::getline(ss, token, ','))
                values.push_back(strip(token));
            StarRecord r;
            if (gaia_style && has_header)
            {
                auto findcol = [&](const char *name)
                {
                    for (size_t i = 0; i < cols.size(); ++i)
                        if (_stricmp(strip(cols[i]).c_str(), name) == 0)
                            return (int)i;
                    return -1;
                };
                int idc = findcol("source_id");
                int rac = findcol("ra");
                int decc = findcol("dec");
                int parc = findcol("parallax");
                int magc = findcol("phot_g_mean_mag");
                if (idc >= 0 && idc < (int)values.size())
                    r.id = values[idc];
                double ra = 0, dec = 0, par = 0;
                try { if (rac >= 0 && rac < (int)values.size()) ra = std::stod(values[rac]); } catch (...) {}
                try { if (decc >= 0 && decc < (int)values.size()) dec = std::stod(values[decc]); } catch (...) {}
                try { if (parc >= 0 && parc < (int)values.size()) par = std::stod(values[parc]); } catch (...) {}
                double dist = (par > 0 ? 1000.0 / par : 1e6);
                double rad = ra * M_PI / 180.0;
                double decr = dec * M_PI / 180.0;
                r.pos.x = dist * cos(decr) * cos(rad);
                r.pos.y = dist * cos(decr) * sin(rad);
                r.pos.z = dist * sin(decr);
                if (magc >= 0 && magc < (int)values.size())
                    try { r.mag = std::stod(values[magc]); } catch (...) {}
            }
            else if (has_header && xcol >= 0 && ycol >= 0 && zcol >= 0)
            {
                // HYG-style header
                if (idcol >= 0 && idcol < (int)values.size()) r.id = values[idcol];
                try { if (xcol < (int)values.size()) r.pos.x = std::stod(values[xcol]); } catch (...) {}
                try { if (ycol < (int)values.size()) r.pos.y = std::stod(values[ycol]); } catch (...) {}
                try { if (zcol < (int)values.size()) r.pos.z = std::stod(values[zcol]); } catch (...) {}
                try { if (magcol >= 0 && magcol < (int)values.size()) r.mag = std::stod(values[magcol]); } catch (...) {}
            }
            else
            {
                // Fallback: old style
                if (values.size() > 0) r.id = values[0];
                if (values.size() > 1) try { r.pos.x = std::stod(values[1]); } catch (...) {}
                if (values.size() > 2) try { r.pos.y = std::stod(values[2]); } catch (...) {}
                if (values.size() > 3) try { r.pos.z = std::stod(values[3]); } catch (...) {}
                if (values.size() > 4) try { r.mag = std::stod(values[4]); } catch (...) {}
            }
            // Only add if at least one coordinate is valid
            if (r.pos.x != 0.0 || r.pos.y != 0.0 || r.pos.z != 0.0)
                out.push_back(r);
        };
        if (!has_header)
            process_line(line);
        while (std::getline(ifs, line))
        {
            if (line.empty())
                continue;
            process_line(line);
        }

        return out;
    }

} // namespace astro
