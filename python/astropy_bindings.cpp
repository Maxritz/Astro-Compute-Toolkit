#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/numpy.h>
#include <pybind11/functional.h>
#include <vector>
#include <optional>
#include <cmath>
#include <numbers>

#include "../include/core/types.h" // your Vec3, StarRecord

namespace py = pybind11;
using namespace pybind11::literals;
using namespace astro;

using RecordList = std::vector<StarRecord>;

// ───────────────────────────────────────────────
// Helper: extract optional float column
// ───────────────────────────────────────────────
template <typename T>
std::optional<T> get_optional(const py::handle &table, const char *colname)
{
    if (!py::hasattr(table, colname))
        return std::nullopt;
    auto col = table.attr(colname);
    if (col.is_none())
        return std::nullopt;
    return col.cast<T>();
}

// ───────────────────────────────────────────────
// StarRecord ← QTable row
// ───────────────────────────────────────────────
StarRecord from_qtable_row(const py::handle &row)
{
    StarRecord r{};

    // Required / core astrometric fields
    auto ra = row.attr("ra").cast<double>();        // deg
    auto dec = row.attr("dec").cast<double>();      // deg
    auto para = row.attr("parallax").cast<float>(); // mas

    // Convert to Cartesian (simple version – you may want full astropy coord transform)
    double cosdec = std::cos(dec * std::numbers::pi / 180.0);
    double sindec = std::sin(dec * std::numbers::pi / 180.0);
    double cosa = std::cos(ra * std::numbers::pi / 180.0);
    double sina = std::sin(ra * std::numbers::pi / 180.0);

    double dist_pc = 1000.0 / para; // naive, no uncertainty handling yet
    r.pos = {
        static_cast<float>(dist_pc * cosa * cosdec),
        static_cast<float>(dist_pc * sina * cosdec),
        static_cast<float>(dist_pc * sindec)};

    r.parallax = para;
    r.pm_ra = row.attr("pmra").cast<float>();
    r.pm_dec = row.attr("pmdec").cast<float>();
    r.radial_velocity = get_optional<float>(row, "radial_velocity").value_or(0.f);
    r.g_mag = get_optional<float>(row, "phot_g_mean_mag").value_or(99.9f);
    r.source_id = row.attr("source_id").cast<uint64_t>();

    return r;
}

// ───────────────────────────────────────────────
// Full table → vector<StarRecord>
// ───────────────────────────────────────────────
RecordList from_astropy_qtable(const py::object &table)
{
    if (!py::isinstance<py::dict>(table.attr("meta")))
    {
        throw py::value_error("Input must be an astropy Table or QTable");
    }

    RecordList records;
    records.reserve(table.attr("shape")[0].cast<size_t>());

    // Iterate rows
    for (const auto &row : table.attr("iterrows")())
    {
        records.push_back(from_qtable_row(row));
    }

    return records;
}

// ───────────────────────────────────────────────
// vector<StarRecord> → QTable
// ───────────────────────────────────────────────
py::object to_astropy_qtable(const RecordList &records,
                             const py::object &original_table = py::none())
{
    py::module_ astropy_table = py::module_::import("astropy.table");
    py::module_ astropy_units = py::module_::import("astropy.units");

    py::list ra_list, dec_list, parallax_list, pmra_list, pmdec_list;
    py::list dist_list, gmag_list, source_id_list;

    for (const auto &r : records)
    {
        double dist_pc = std::sqrt(r.pos.x * r.pos.x +
                                   r.pos.y * r.pos.y +
                                   r.pos.z * r.pos.z);
        double ra_rad = std::atan2(r.pos.y, r.pos.x);
        double dec_rad = std::asin(r.pos.z / dist_pc);

        ra_list.append(ra_rad * 180.0 / std::numbers::pi * astropy_units.attr("deg"));
        dec_list.append(dec_rad * 180.0 / std::numbers::pi * astropy_units.attr("deg"));
        parallax_list.append(1000.0 / dist_pc * astropy_units.attr("mas"));
        pmra_list.append(r.pm_ra * astropy_units.attr("mas/yr"));
        pmdec_list.append(r.pm_dec * astropy_units.attr("mas/yr"));
        dist_list.append(dist_pc * astropy_units.attr("pc"));
        gmag_list.append(r.g_mag);
        source_id_list.append(r.source_id);
    }

    py::dict data;
    data["ra"] = ra_list;
    data["dec"] = dec_list;
    data["parallax"] = parallax_list;
    data["pmra"] = pmra_list;
    data["pmdec"] = pmdec_list;
    data["distance"] = dist_list;
    data["phot_g_mean_mag"] = gmag_list;
    data["source_id"] = source_id_list;

    auto qtable = astropy_table.attr("QTable")(data);

    if (!original_table.is_none())
    {
        qtable.attr("meta") = original_table.attr("meta");
    }

    return qtable;
}

} // namespace astro

PYBIND11_MODULE(_astro_compute, m)
{
    m.doc() = "Astro Compute Toolkit – Astropy interoperability";

    py::class_<astro::StarRecord>(m, "StarRecord");

    m.def("from_astropy_qtable",
          &astro::from_astropy_qtable,
          "Convert astropy QTable → list[StarRecord]",
          "table"_a);

    m.def("to_astropy_qtable",
          &astro::to_astropy_qtable,
          "Convert list[StarRecord] → astropy QTable",
          "records"_a,
          "original_table"_a = py::none());
}
