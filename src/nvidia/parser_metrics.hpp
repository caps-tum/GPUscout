/**
 * Metric analysis based on metric data collected from Nsight Compute CLI
 * Keep the number of metrics as less as possible to minimize tool overhead
 * 
 * @author Soumya Sen
 */

#ifndef PARSER_METRICS_HPP
#define PARSER_METRICS_HPP

#include <cstring>
#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <string>
#include <vector>
#include <tuple>
#include <fstream>
#include <sstream>
#include <utility>
#include <algorithm>
#include <memory>
#include <cmath>
#include <locale>
#include "../utilities/metric_helpers.hpp"
#include "../utilities/json.hpp"

using json = nlohmann::json;
using metric_helpers::Metric;
using metric_helpers::scale;
using metric_helpers::sum;
using metric_helpers::missed;
using metric_helpers::ratio;
using metric_helpers::print_quantity;
using metric_helpers::difference;
using metric_helpers::metric_to_json;

/// @brief Metric data to collect from Nsight Compute CLI

// A field's presence does not indicate that the metric was collected.
struct cuda_metrics
{
    Metric sm__warps_active;
    Metric smsp__warps_active;
    Metric smsp__warp_issue_stalled_barrier_per_warp_active;
    Metric smsp__warp_issue_stalled_membar_per_warp_active;
    Metric smsp__warp_issue_stalled_short_scoreboard_per_warp_active;
    Metric smsp__warp_issue_stalled_wait_per_warp_active;
    Metric smsp__warp_issue_stalled_long_scoreboard_per_warp_active;
    Metric smsp__warp_issue_stalled_lg_throttle_per_warp_active;
    Metric smsp__warp_issue_stalled_mio_throttle_per_warp_active;
    Metric smsp__warp_issue_stalled_tex_throttle_per_warp_active;
    Metric smsp__sass_average_data_bytes_per_wavefront_mem_shared;
    Metric smsp__sass_average_data_bytes_per_wavefront_mem_shared_op_ld;
    Metric smsp__inst_executed_op_global_ld;
    Metric smsp__sass_inst_executed_op_global;
    Metric smsp__inst_executed_op_local_ld;
    Metric smsp__inst_executed_op_local_st;
    Metric smsp__inst_executed_op_ldgsts;
    Metric smsp__sass_inst_executed;
    Metric sm__sass_inst_executed_op_global_red;
    Metric sm__sass_inst_executed_op_global_ld;
    Metric sm__sass_inst_executed_op_global_st;
    Metric sm__sass_inst_executed_op_local_ld;
    Metric sm__sass_inst_executed_op_local_st;
    Metric sm__sass_inst_executed_op_shared_atom;
    Metric sm__sass_inst_executed_op_shared_ld;
    Metric sm__sass_inst_executed_op_shared_st;
    Metric sm__sass_inst_executed_op_texture;
    Metric sm__sass_branch_targets;
    Metric sm__sass_branch_targets_threads_divergent;
    Metric sm__sass_data_bytes_mem_shared_op_atom;
    Metric smsp__sass_thread_inst_executed_op_conversion_pred_on;
    Metric smsp__sass_thread_inst_executed_pred_on;
    Metric smsp__thread_inst_executed_per_inst_executed;
    Metric lts__t_sectors_srcunit_tex_aperture_device_op_write_lookup_miss;
    Metric lts__t_sectors_srcunit_tex_aperture_device_op_read_lookup_miss;
    Metric lts__t_sector_op_read_hit_rate;
    Metric lts__t_sector_op_write_hit_rate;
    Metric lts__t_sector_hit_rate;
    Metric lts__t_sectors_srcunit_tex_aperture_device_op_atom;
    Metric lts__t_sectors_srcunit_tex_aperture_device_op_red;
    Metric lts__t_sectors_srcunit_tex_aperture_device_op_atom_lookup_hit;
    Metric lts__t_sectors_srcunit_tex_aperture_device_op_red_lookup_hit;
    Metric lts__t_sectors_srcunit_tex;
    Metric lts__t_sectors_srcunit_tex_lookup_hit;
    Metric lts__t_sectors_srcunit_tex_op_read_lookup_hit;
    Metric lts__t_sectors_srcunit_tex_op_read;
    Metric lts__t_sectors_srcunit_tex_op_write_lookup_hit;
    Metric lts__t_sectors_srcunit_tex_op_write;
    Metric lts__t_sectors_srcunit_tex_aperture_sysmem_op_read_lookup_miss;
    Metric lts__t_sectors_srcunit_tex_aperture_sysmem_op_write_lookup_miss;
    Metric lts__t_sectors_srcunit_tex_aperture_peer_op_read_lookup_miss;
    Metric lts__t_sectors_srcunit_tex_aperture_peer_op_write_lookup_miss;
    Metric l1tex__data_bank_conflicts_pipe_lsu_mem_shared_op_ld;
    Metric l1tex__data_pipe_lsu_wavefronts_mem_shared_op_ld;
    Metric l1tex__data_pipe_lsu_wavefronts_mem_shared_op_st;
    Metric l1tex__t_sector_hit_rate;
    Metric l1tex__t_sector_pipe_lsu_mem_global_op_red_hit_rate;
    Metric l1tex__t_sector_pipe_lsu_mem_global_op_atom_hit_rate;
    Metric l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate;
    Metric l1tex__t_sector_pipe_lsu_mem_global_op_st_hit_rate;
    Metric l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate;
    Metric l1tex__t_sector_pipe_lsu_mem_local_op_st_hit_rate;
    Metric l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate;
    Metric l1tex__t_sectors_pipe_lsu_mem_global_op_red;
    Metric l1tex__t_sectors_pipe_lsu_mem_global_op_atom;
    Metric l1tex__t_sectors_pipe_lsu_mem_global_op_ld;
    Metric l1tex__t_sectors_pipe_lsu_mem_global_op_st;
    Metric l1tex__t_sectors_pipe_lsu_mem_local_op_ld;
    Metric l1tex__t_sectors_pipe_lsu_mem_local_op_st;
    Metric l1tex__t_sectors_pipe_tex_mem_texture_op_tex;
    Metric l1tex__m_xbar2l1tex_read_sectors_mem_lg_op_ld_bandwidth;
    Metric l1tex__average_t_sectors_per_request_pipe_lsu_mem_global_op_ld;
    Metric memory_l2_theoretical_sectors_global;
    Metric memory_l2_theoretical_sectors_global_ideal;
    Metric memory_l1_wavefronts_shared;
    Metric memory_l1_wavefronts_shared_ideal;
    Metric smsp__thread_inst_executed_pred_on_per_inst_executed;
};

struct kernel_metrics
{
    int id = 0;
    std::string kernel_name;
    cuda_metrics metrics_list{};
};

void load_data_memory_flow(const kernel_metrics &);
void atomic_data_memory_flow(const kernel_metrics &);
void texture_data_memory_flow(const kernel_metrics &);
void shared_data_memory_flow(const kernel_metrics &);
void bypass_L1(const kernel_metrics &);
void coalescing_efficiency(const kernel_metrics &);
void shared_memory_bank_conflict(const kernel_metrics &);
// void stalls_static_analysis_relation(const kernel_metrics&);

static inline std::string trim_copy(const std::string &s)
{
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) start++;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

static inline std::vector<std::string> parse_csv_line(const std::string &line)
{
    std::vector<std::string> fields;
    std::string current;
    bool in_quotes = false;
    for (size_t i = 0; i < line.size(); ++i)
    {
        char c = line[i];
        if (c == '"')
        {
            if (in_quotes && i + 1 < line.size() && line[i + 1] == '"')
            {
                // Escaped quote inside a quoted field
                current.push_back('"');
                ++i;
            }
            else
            {
                in_quotes = !in_quotes;
            }
        }
        else if (c == ',' && !in_quotes)
        {
            fields.push_back(trim_copy(current));
            current.clear();
        }
        else
        {
            current.push_back(c);
        }
    }
    fields.push_back(trim_copy(current));
    return fields;
}

/// @brief Parse a finite metric value using '.' as the decimal separator.
/// @param value_str Numeric text, optionally containing comma thousands separators or scientific notation.
/// @param value Receives the parsed value on success; unchanged on failure.
/// @return true if parsing succeeds and the entire input is consumed.
static inline bool parse_metric_value(const std::string &value_str, double &value)
{
    const std::string trimmed = trim_copy(value_str);
    if (trimmed.empty()) return false;

    std::string cleaned;
    cleaned.reserve(trimmed.size());
    for (char c : trimmed)
    {
        // Keep digits, sign, decimal point and exponent markers; drop thousands separators
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.' || c == '-' || c == '+' || c == 'e' || c == 'E')
        {
            cleaned.push_back(c);
        }
        else if (c!= ',') // Drop commas (thousands separators)
        {
            // Invalid character for a number
            return false;
        }
    }

    // Parse using '.' as the decimal separator, independent of system locale.
    std::istringstream stream(cleaned);
    stream.imbue(std::locale::classic());

    double parsed_value = 0.0;
    if (!(stream >> parsed_value))
        return false;

    // Allow trailing whitespace, but reject any remaining characters.
    stream >> std::ws;
    if (!stream.eof())
        return false;

    // Reject non-finite values before they enter metric calculations.
    if (!std::isfinite(parsed_value))
        return false;

    // Update the output only after all validation checks have passed.
    value = parsed_value;
    return true;
}

/// @brief Parse the cuda metrics file to store the values in variables
/// @param filename cuda metrics file
/// @return stored metric values for each kernel
std::unordered_map<std::string, kernel_metrics> create_metrics(const std::string &filename)
{
    std::vector<std::vector<std::string>> data;

    int idx_id = -1;
    int idx_kernel_name = -1;
    int idx_section_name = -1;
    int idx_metric_name = -1;
    int idx_metric_value = -1;

    std::fstream file(filename, std::ios::in);
    if (file.is_open())
    {
        std::string line;

        // Skip non-CSV preamble; stop at first line that looks like CSV (starts with a quote)
        while (std::getline(file, line))
        {
            if (!line.empty() && line.front() == '"') break;
        }

        if (!file.good() && (line.empty() || line.front() != '"'))
        {
            std::cout << "Could not find CSV header in file: " << filename << std::endl;
            return {};
        }

        // Parse header with quote-aware CSV
        auto header_fields = parse_csv_line(line);
        for (size_t i = 0; i < header_fields.size(); ++i)
        {
            const std::string &h = header_fields[i];
            if (h == "ID") idx_id = static_cast<int>(i);
            else if (h == "Kernel Name") idx_kernel_name = static_cast<int>(i);
            else if (h == "Section Name") idx_section_name = static_cast<int>(i);
            else if (h == "Metric Name") idx_metric_name = static_cast<int>(i);
            else if (h == "Metric Value") idx_metric_value = static_cast<int>(i);
        }

        // Read remaining lines
        while (std::getline(file, line))
        {
            if (line.empty()) continue;
            data.push_back(parse_csv_line(line));
        }
    }
    else
    {
        std::cout << "Could not open the file: " << filename << std::endl;
        return {};
    }

    // Parsing the metrics file to store the values in the variables
    // Log file content header looks like:
    // "ID","Process ID","Process Name","Host Name","Kernel Name","Kernel Time","Context","Stream","Section Name","Metric Name","Metric Unit","Metric Value"

    std::unordered_map<std::string, kernel_metrics> metric_map;

    if (idx_kernel_name < 0 || idx_metric_name < 0 || idx_metric_value < 0)
    {
        std::cout << "CSV header missing required columns in: " << filename << std::endl;
        return {};
    }

    for (const auto &row : data)
    {
        // Validate row width
        if (static_cast<int>(row.size()) <= idx_metric_name || static_cast<int>(row.size()) <= idx_metric_value || static_cast<int>(row.size()) <= idx_kernel_name) continue;
        if (idx_section_name >= 0 && static_cast<int>(row.size()) > idx_section_name)
        {
            if (row[idx_section_name] != "Command line profiler metrics") continue;
        }

        const std::string &kernel_name = row[idx_kernel_name];
        if (kernel_name.empty()) continue;

        // Get or create kernel entry (value-init to zero-initialize metrics)
        auto [it, inserted] = metric_map.try_emplace(kernel_name, kernel_metrics{});
        kernel_metrics &kernel_obj = it->second;
        if (inserted)
        {
            // Prefer "ID" if present, else fallback to Process ID (index 1)
            int id_val = 0;
            if (idx_id >= 0 && static_cast<int>(row.size()) > idx_id)
            {
                try { id_val = std::stoi(row[idx_id]); } catch (...) { id_val = 0; }
            }
            else if (static_cast<int>(row.size()) > 1)
            {
                try { id_val = std::stoi(row[1]); } catch (...) { id_val = 0; }
            }
            kernel_obj.id = id_val;
            kernel_obj.kernel_name = kernel_name;
        }

        const std::string &metric_name = row[idx_metric_name];
        if (metric_name.empty()) continue;

        double value = 0.0;
        if (!parse_metric_value(row[idx_metric_value], value))
            continue;

        if (metric_name == "smsp__sass_inst_executed.sum")
        {
            kernel_obj.metrics_list.smsp__sass_inst_executed = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_lsu_mem_global_op_st.sum") 
        { 
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_lsu_mem_global_op_st = value; 
        }
        if (metric_name == "smsp__sass_inst_executed_op_global.sum") 
        { 
            kernel_obj.metrics_list.smsp__sass_inst_executed_op_global = value; 
        }
        if (metric_name == "smsp__warps_active.sum")
        {
            kernel_obj.metrics_list.smsp__warps_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_barrier_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_barrier_per_warp_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_membar_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_membar_per_warp_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_short_scoreboard_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_short_scoreboard_per_warp_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_wait_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_wait_per_warp_active = value;
        }
        if (metric_name == "smsp__thread_inst_executed_per_inst_executed.ratio")
        {
            kernel_obj.metrics_list.smsp__thread_inst_executed_per_inst_executed = value;
        }
        if (metric_name == "sm__sass_branch_targets.avg")
        {
            kernel_obj.metrics_list.sm__sass_branch_targets = value;
        }
        if (metric_name == "sm__sass_branch_targets_threads_divergent.avg")
        {
            kernel_obj.metrics_list.sm__sass_branch_targets_threads_divergent = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_long_scoreboard_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active = value;
        }
        if (metric_name == "sm__warps_active.avg.pct_of_peak_sustained_active")
        {
            kernel_obj.metrics_list.sm__warps_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_lg_throttle_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_lg_throttle_per_warp_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_mio_throttle_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_mio_throttle_per_warp_active = value;
        }
        if (metric_name == "smsp__warp_issue_stalled_tex_throttle_per_warp_active.pct")
        {
            kernel_obj.metrics_list.smsp__warp_issue_stalled_tex_throttle_per_warp_active = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_global_red.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_global_red = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_shared_atom.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_shared_atom = value;
        }
        if (metric_name == "l1tex__data_pipe_lsu_wavefronts_mem_shared_op_ld.sum")
        {
            kernel_obj.metrics_list.l1tex__data_pipe_lsu_wavefronts_mem_shared_op_ld = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_shared_ld.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_shared_ld = value;
        }
        if (metric_name == "l1tex__data_pipe_lsu_wavefronts_mem_shared_op_st.sum")
        {
            kernel_obj.metrics_list.l1tex__data_pipe_lsu_wavefronts_mem_shared_op_st = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_shared_st.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_shared_st = value;
        }
        if (metric_name == "smsp__sass_average_data_bytes_per_wavefront_mem_shared.pct")
        {
            kernel_obj.metrics_list.smsp__sass_average_data_bytes_per_wavefront_mem_shared = value;
        }
        if (metric_name == "smsp__inst_executed_op_local_ld.sum")
        {
            kernel_obj.metrics_list.smsp__inst_executed_op_local_ld = value;
        }
        if (metric_name == "smsp__inst_executed_op_local_st.sum")
        {
            kernel_obj.metrics_list.smsp__inst_executed_op_local_st = value;
        }
        if (metric_name == "l1tex__t_sector_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_hit_rate = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_global_ld.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_global_ld = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_local_ld.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_local_ld = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_lsu_mem_global_op_ld.sum")
        {
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_lsu_mem_global_op_ld = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate = value;
        }
        if (metric_name == "lts__t_sector_op_read_hit_rate.pct")
        {
            kernel_obj.metrics_list.lts__t_sector_op_read_hit_rate = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_lsu_mem_local_op_ld.sum")
        {
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_lsu_mem_local_op_ld = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_lsu_mem_global_op_red.sum")
        {
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_lsu_mem_global_op_red = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_lsu_mem_global_op_atom.sum")
        {
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_lsu_mem_global_op_atom = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_lsu_mem_global_op_red_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_lsu_mem_global_op_red_hit_rate = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_lsu_mem_global_op_atom_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_lsu_mem_global_op_atom_hit_rate = value;
        }
        if (metric_name == "sm__sass_data_bytes_mem_shared_op_atom.sum")
        {
            kernel_obj.metrics_list.sm__sass_data_bytes_mem_shared_op_atom = value;
        }
        if (metric_name == "l1tex__m_xbar2l1tex_read_sectors_mem_lg_op_ld.sum.pct_of_peak_sustained_elapsed")
        {
            kernel_obj.metrics_list.l1tex__m_xbar2l1tex_read_sectors_mem_lg_op_ld_bandwidth = value;
        }
        if (metric_name == "l1tex__average_t_sectors_per_request_pipe_lsu_mem_global_op_ld.ratio")
        {
            kernel_obj.metrics_list.l1tex__average_t_sectors_per_request_pipe_lsu_mem_global_op_ld = value;
        }
        if (metric_name == "smsp__inst_executed_op_global_ld.sum")
        {
            kernel_obj.metrics_list.smsp__inst_executed_op_global_ld = value;
        }
        if (metric_name == "memory_l2_theoretical_sectors_global")
        {
            kernel_obj.metrics_list.memory_l2_theoretical_sectors_global = value;
        }
        if (metric_name == "memory_l2_theoretical_sectors_global_ideal")
        {
            kernel_obj.metrics_list.memory_l2_theoretical_sectors_global_ideal = value;
        }
        if (metric_name == "memory_l1_wavefronts_shared")
        {
            kernel_obj.metrics_list.memory_l1_wavefronts_shared = value;
        }
        if (metric_name == "memory_l1_wavefronts_shared_ideal")
        {
            kernel_obj.metrics_list.memory_l1_wavefronts_shared_ideal = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_texture.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_texture = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_tex_mem_texture_op_tex.sum")
        {
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_tex_mem_texture_op_tex = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate = value;
        }
        if (metric_name == "smsp__sass_average_data_bytes_per_wavefront_mem_shared_op_ld.pct")
        {
            kernel_obj.metrics_list.smsp__sass_average_data_bytes_per_wavefront_mem_shared_op_ld = value;
        }
        if (metric_name == "l1tex__t_sectors_pipe_lsu_mem_local_op_st.sum")
        {
            kernel_obj.metrics_list.l1tex__t_sectors_pipe_lsu_mem_local_op_st = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_lsu_mem_local_op_st_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_lsu_mem_local_op_st_hit_rate = value;
        }
        if (metric_name == "l1tex__t_sector_pipe_lsu_mem_global_op_st_hit_rate.pct")
        {
            kernel_obj.metrics_list.l1tex__t_sector_pipe_lsu_mem_global_op_st_hit_rate = value;
        }
        if (metric_name == "lts__t_sector_op_write_hit_rate.pct")
        {
            kernel_obj.metrics_list.lts__t_sector_op_write_hit_rate = value;
        }
        if (metric_name == "lts__t_sector_hit_rate.pct")
        {
            kernel_obj.metrics_list.lts__t_sector_hit_rate = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_global_st.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_global_st = value;
        }
        if (metric_name == "sm__sass_inst_executed_op_local_st.sum")
        {
            kernel_obj.metrics_list.sm__sass_inst_executed_op_local_st = value;
        }
        if (metric_name == "smsp__inst_executed_op_ldgsts.sum")
        {
            kernel_obj.metrics_list.smsp__inst_executed_op_ldgsts = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_op_read_lookup_hit.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_op_read_lookup_hit = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_op_read.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_op_read = value; 
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_op_write_lookup_hit.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_op_write_lookup_hit = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_op_write.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_op_write = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_sysmem_op_read_lookup_miss.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_sysmem_op_read_lookup_miss = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_sysmem_op_write_lookup_miss.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_sysmem_op_write_lookup_miss = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_peer_op_read_lookup_miss.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_peer_op_read_lookup_miss = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_peer_op_write_lookup_miss.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_peer_op_write_lookup_miss = value;
        }
        if (metric_name == "smsp__sass_thread_inst_executed_op_conversion_pred_on.sum")
        {
            kernel_obj.metrics_list.smsp__sass_thread_inst_executed_op_conversion_pred_on = value;
        }
        if (metric_name == "smsp__sass_thread_inst_executed_pred_on.sum")
        {
            kernel_obj.metrics_list.smsp__sass_thread_inst_executed_pred_on = value;
        }
        if (metric_name == "l1tex__data_bank_conflicts_pipe_lsu_mem_shared_op_ld.sum")
        {
            kernel_obj.metrics_list.l1tex__data_bank_conflicts_pipe_lsu_mem_shared_op_ld = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_device_op_read_lookup_miss.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_device_op_read_lookup_miss = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_device_op_write_lookup_miss.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_device_op_write_lookup_miss = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_device_op_atom.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_device_op_atom = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_device_op_red.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_device_op_red = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_device_op_atom_lookup_hit.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_device_op_atom_lookup_hit = value;
        }
        if (metric_name == "lts__t_sectors_srcunit_tex_aperture_device_op_red_lookup_hit.sum")
        {
            kernel_obj.metrics_list.lts__t_sectors_srcunit_tex_aperture_device_op_red_lookup_hit = value;
        }
        if (metric_name == "smsp__thread_inst_executed_pred_on_per_inst_executed.ratio")
        {
            kernel_obj.metrics_list.smsp__thread_inst_executed_pred_on_per_inst_executed = value;
        }

    }
    // std::cout << metric_obj.smsp__warp_issue_stalled_long_scoreboard_per_warp_active + metric_obj.smsp__warp_issue_stalled_wait_per_warp_active << std::endl;
    // std::cout << metric_map["bodyForce(Body *, float, int)"].kernel_name << " : " << metric_map["bodyForce(Body *, float, int)"].metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active + metric_map["bodyForce(Body *, float, int)"].metrics_list.smsp__warp_issue_stalled_wait_per_warp_active << std::endl;

    return metric_map;
}

// Maual export of miscellaneous metrics to JSON instead of using NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE macro, which does not support converting to null when the value is not available or non-finite.
inline json export_misc_metrics(const cuda_metrics &m)
{
    return {
        {"sm__warps_active", metric_to_json(m.sm__warps_active)},
        {"smsp__warps_active", metric_to_json(m.smsp__warps_active)},
        {"smsp__warp_issue_stalled_barrier_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_barrier_per_warp_active)},
        {"smsp__warp_issue_stalled_membar_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_membar_per_warp_active)},
        {"smsp__warp_issue_stalled_short_scoreboard_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_short_scoreboard_per_warp_active)},
        {"smsp__warp_issue_stalled_wait_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_wait_per_warp_active)},
        {"smsp__warp_issue_stalled_long_scoreboard_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_long_scoreboard_per_warp_active)},
        {"smsp__warp_issue_stalled_lg_throttle_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_lg_throttle_per_warp_active)},
        {"smsp__warp_issue_stalled_mio_throttle_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_mio_throttle_per_warp_active)},
        {"smsp__warp_issue_stalled_tex_throttle_per_warp_active", metric_to_json(m.smsp__warp_issue_stalled_tex_throttle_per_warp_active)},
        {"smsp__sass_thread_inst_executed_op_conversion_pred_on", metric_to_json(m.smsp__sass_thread_inst_executed_op_conversion_pred_on)},
        {"smsp__sass_thread_inst_executed_pred_on", metric_to_json(m.smsp__sass_thread_inst_executed_pred_on)},
        {"smsp__thread_inst_executed_pred_on_per_inst_executed", metric_to_json(m.smsp__thread_inst_executed_pred_on_per_inst_executed)}
    };
}

// @brief Calculate L1 and L2 memory flow metrics from the available atomic operation metrics.
inline void calculate_atomic_memory_flow(const kernel_metrics &all_metrics, Metric &l1_bytes, Metric &l1_hit_rate, Metric &l2_bytes, Metric &l2_hit_rate, Metric &l2_miss_bytes)
{
    const auto &m = all_metrics.metrics_list;
    // Leave unavailable quantities as N/A, even if the caller reuses its variables.
    l1_bytes = l1_hit_rate = l2_bytes = l2_hit_rate = l2_miss_bytes = Metric{};

    const auto &l1_atom = m.l1tex__t_sectors_pipe_lsu_mem_global_op_atom;
    const auto &l1_red = m.l1tex__t_sectors_pipe_lsu_mem_global_op_red;
    const auto &l1_atom_rate = m.l1tex__t_sector_pipe_lsu_mem_global_op_atom_hit_rate;
    const auto &l1_red_rate = m.l1tex__t_sector_pipe_lsu_mem_global_op_red_hit_rate;

    // Weight each L1 hit percentage by its sector count. A zero-count category contributes nothing.
    if (l1_atom && l1_red)
    {
        const double sectors = *l1_atom + *l1_red;
        l1_bytes = 32.0 * sectors;

        if (sectors > 0.0 && (*l1_atom == 0.0 || l1_atom_rate) && (*l1_red == 0.0 || l1_red_rate))
            l1_hit_rate = (*l1_atom * l1_atom_rate.value_or(0.0) + *l1_red * l1_red_rate.value_or(0.0)) / sectors;
    }

    // L2 totals and hits must cover the same requests: atomics and reductions from SM L1TEX targeting local device memory.
    const auto &l2_atom = m.lts__t_sectors_srcunit_tex_aperture_device_op_atom;
    const auto &l2_red = m.lts__t_sectors_srcunit_tex_aperture_device_op_red;
    const auto &l2_atom_hits = m.lts__t_sectors_srcunit_tex_aperture_device_op_atom_lookup_hit;
    const auto &l2_red_hits = m.lts__t_sectors_srcunit_tex_aperture_device_op_red_lookup_hit;
    // Measure L2 activity at L2, using the same source and operations for totals and hits.
    if (l2_atom && l2_red)
    {
        const double sectors = *l2_atom + *l2_red;
        l2_bytes = 32.0 * sectors;

        if ((*l2_atom == 0.0 || l2_atom_hits) && (*l2_red == 0.0 || l2_red_hits))
        {
            const double atom_hits = l2_atom_hits.value_or(0.0);
            const double red_hits = l2_red_hits.value_or(0.0);

            if (atom_hits <= *l2_atom && red_hits <= *l2_red)
            {
                // L2 miss sector volume.
                l2_miss_bytes = 32.0 * ((*l2_atom - atom_hits) + (*l2_red - red_hits));
                if (sectors > 0.0)
                    l2_hit_rate = 100.0 * (atom_hits + red_hits) / sectors;
            }
        }
    }
}

// Build memory-flow quantities from the metrics available.
// Missing inputs propagate to unavailable results, serialized as JSON null.
json total_memory_flow(const kernel_metrics &all_metrics, int total_SM)
{
    const auto &m = all_metrics.metrics_list;

    // ----------------  Global Memory traffic ---------------- 
    const auto global_instructions = sum({m.sm__sass_inst_executed_op_global_ld, m.sm__sass_inst_executed_op_global_st});
    const auto global_loads_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_lsu_mem_global_op_ld, 32.0);
    const auto global_stores_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_lsu_mem_global_op_st, 32.0);
    const auto global_loads_l1_to_l2_bytes = missed(global_loads_to_l1_bytes, m.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate);
    const auto global_stores_l1_to_l2_bytes = missed(global_stores_to_l1_bytes, m.l1tex__t_sector_pipe_lsu_mem_global_op_st_hit_rate);
    const auto global_data_per_instr_bytes = ratio(sum({global_loads_to_l1_bytes, global_stores_to_l1_bytes}), m.smsp__sass_inst_executed);

    // ----------------  Local Memory traffic ---------------- 
    const auto local_instructions = sum({m.sm__sass_inst_executed_op_local_ld, m.sm__sass_inst_executed_op_local_st});
    const auto local_loads_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_lsu_mem_local_op_ld, 32.0);
    const auto local_stores_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_lsu_mem_local_op_st, 32.0);
    // Register spilling: estimate local L1 misses separately for loads and stores.
    // The store term is an approximation for this analysis, not the graph's L2 write volume.
    const auto local_load_l1_missed_sectors = missed(m.l1tex__t_sectors_pipe_lsu_mem_local_op_ld, m.l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate);
    const auto local_store_l1_missed_sectors = missed(m.l1tex__t_sectors_pipe_lsu_mem_local_op_st, m.l1tex__t_sector_pipe_lsu_mem_local_op_st_hit_rate);
    // The spilling denominator covers L2 sectors from L1TEX across all apertures.
    const auto total_l2_queries = m.lts__t_sectors_srcunit_tex;
    const auto estimated_l2_queries_lmem_allSM = sum({local_load_l1_missed_sectors, local_store_l1_missed_sectors});
    const auto l2_queries_lmem_percent = ratio(estimated_l2_queries_lmem_allSM, total_l2_queries, 100.0);
    const auto local_loads_l1_to_l2_bytes = scale(local_load_l1_missed_sectors, 32.0);
    const auto local_stores_l1_to_l2_bytes = scale(local_store_l1_missed_sectors, 32.0);

    // ---------------- Texture Memory traffic ---------------- 
    const auto texture_loads_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_tex_mem_texture_op_tex, 32.0);
    const auto texture_loads_l1_to_l2_bytes = missed(texture_loads_to_l1_bytes, m.l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate);

    // ---------------- L2 read/write activity from L1TEX across all memory apertures ----------------
    const auto l1tex_l2_read_hit_perc = ratio(m.lts__t_sectors_srcunit_tex_op_read_lookup_hit, m.lts__t_sectors_srcunit_tex_op_read, 100.0);
    const auto l1tex_l2_write_hit_perc = ratio(m.lts__t_sectors_srcunit_tex_op_write_lookup_hit, m.lts__t_sectors_srcunit_tex_op_write, 100.0);
    const auto l1tex_l2_write_bytes = scale(m.lts__t_sectors_srcunit_tex_op_write, 32.0);

    // ---------------- L2 activity from L1TEX targeting device memory ----------------
    const auto &l2_read_miss_sectors = m.lts__t_sectors_srcunit_tex_aperture_device_op_read_lookup_miss;
    const auto &l2_write_miss_sectors = m.lts__t_sectors_srcunit_tex_aperture_device_op_write_lookup_miss;
    const auto l1tex_device_l2_read_miss_bytes = scale(l2_read_miss_sectors, 32.0);
    const auto l1tex_device_l2_write_miss_bytes = scale(l2_write_miss_sectors, 32.0);

    // ---------------- Atomic/reduction traffic ----------------
    Metric global_atomics_to_l1_bytes, global_atomics_l1_cache_hit_perc;
    Metric global_atomics_l1_to_l2_bytes, global_atomics_l2_cache_hit_perc;
    Metric global_atomics_l2_to_dram_bytes;
    calculate_atomic_memory_flow(all_metrics, global_atomics_to_l1_bytes, global_atomics_l1_cache_hit_perc, global_atomics_l1_to_l2_bytes, global_atomics_l2_cache_hit_perc, global_atomics_l2_to_dram_bytes);

    // ---------------- Shared Memory activity ----------------
    const auto shared_instructions = sum({m.sm__sass_inst_executed_op_shared_ld, m.sm__sass_inst_executed_op_shared_st});
    const auto shared_bank_conflict = m.l1tex__data_bank_conflicts_pipe_lsu_mem_shared_op_ld;

    return {
        {"general", {
            {"total_instructions", metric_to_json(m.smsp__sass_inst_executed)},
            {"l1_cache_hit_perc", metric_to_json(m.l1tex__t_sector_hit_rate)},
            {"l2_queries", metric_to_json(total_l2_queries)},
            {"loads_l2_cache_hit_perc", metric_to_json(l1tex_l2_read_hit_perc)},
            {"stores_l2_cache_hit_perc", metric_to_json(l1tex_l2_write_hit_perc)},

            // L2 activity from L1TEX across all memory apertures
            {"l1tex_l2_write_bytes", metric_to_json(l1tex_l2_write_bytes)},
            // Read/Write hits/misses from L1TEX through L2 to Device Memory
            {"l1tex_device_l2_read_miss_bytes", metric_to_json(l1tex_device_l2_read_miss_bytes)},
            {"l1tex_device_l2_write_miss_bytes", metric_to_json(l1tex_device_l2_write_miss_bytes)},
            // Read/Write misses from L1TEX through L2 to System Memory
            {"l1tex_sysmem_l2_read_miss_bytes", metric_to_json(scale(m.lts__t_sectors_srcunit_tex_aperture_sysmem_op_read_lookup_miss, 32.0))},
            {"l1tex_sysmem_l2_write_miss_bytes", metric_to_json(scale(m.lts__t_sectors_srcunit_tex_aperture_sysmem_op_write_lookup_miss, 32.0))},
            // Read/Write misses from L1TEX through L2 to Peer Memory
            {"l1tex_peer_l2_read_miss_bytes", metric_to_json(scale(m.lts__t_sectors_srcunit_tex_aperture_peer_op_read_lookup_miss, 32.0))},
            {"l1tex_peer_l2_write_miss_bytes", metric_to_json(scale(m.lts__t_sectors_srcunit_tex_aperture_peer_op_write_lookup_miss, 32.0))},
        }},
        {"global", {
            {"instructions", metric_to_json(global_instructions)},
            {"bytes_per_instruction", metric_to_json(global_data_per_instr_bytes)},

            {"loads_instructions", metric_to_json(m.sm__sass_inst_executed_op_global_ld)},
            {"loads_to_l1_bytes", metric_to_json(global_loads_to_l1_bytes)},
            {"loads_l1_cache_hit_perc", metric_to_json(m.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate)},
            {"loads_l1_to_l2_bytes", metric_to_json(global_loads_l1_to_l2_bytes)},

            {"stores_instructions", metric_to_json(m.sm__sass_inst_executed_op_global_st)},
            {"stores_to_l1_bytes", metric_to_json(global_stores_to_l1_bytes)},
            {"stores_l1_cache_hit_perc", metric_to_json(m.l1tex__t_sector_pipe_lsu_mem_global_op_st_hit_rate)},
            {"stores_l1_to_l2_bytes", metric_to_json(global_stores_l1_to_l2_bytes)},

            {"atomic_to_l1_bytes", metric_to_json(global_atomics_to_l1_bytes)},
            {"atomic_l1_cache_hit_perc", metric_to_json(global_atomics_l1_cache_hit_perc)},
            {"atomics_l1_to_l2_bytes", metric_to_json(global_atomics_l1_to_l2_bytes)},
            {"atomics_l2_cache_hit_perc", metric_to_json(global_atomics_l2_cache_hit_perc)},
            {"atomics_l2_to_dram_bytes", metric_to_json(global_atomics_l2_to_dram_bytes)},
        }},
        {"local", {
            {"instructions", metric_to_json(local_instructions)},
            {"l2_queries_perc", metric_to_json(l2_queries_lmem_percent)},

            {"loads_instructions", metric_to_json(m.sm__sass_inst_executed_op_local_ld)},
            {"loads_to_l1_bytes", metric_to_json(local_loads_to_l1_bytes)},
            {"loads_l1_cache_hit_perc", metric_to_json(m.l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate)},
            {"loads_l1_to_l2_bytes", metric_to_json(local_loads_l1_to_l2_bytes)},

            {"stores_instructions", metric_to_json(m.sm__sass_inst_executed_op_local_st)},
            {"stores_to_l1_bytes", metric_to_json(local_stores_to_l1_bytes)},
            {"stores_l1_cache_hit_perc", metric_to_json(m.l1tex__t_sector_pipe_lsu_mem_local_op_st_hit_rate)},
            {"stores_l1_to_l2_bytes", metric_to_json(local_stores_l1_to_l2_bytes)},
        }},
        {"shared", {
            {"instructions", metric_to_json(shared_instructions)},

            {"loads_instructions", metric_to_json(m.sm__sass_inst_executed_op_shared_ld)},
            {"loads_efficiency_perc", metric_to_json(m.smsp__sass_average_data_bytes_per_wavefront_mem_shared_op_ld)},
            {"loads_bank_conflict", metric_to_json(shared_bank_conflict)},

            {"stores_instructions", metric_to_json(m.sm__sass_inst_executed_op_shared_st)},
            {"ldgsts_instructions", metric_to_json(m.smsp__inst_executed_op_ldgsts)},
        }},
        {"texture", {
            {"instructions", metric_to_json(m.sm__sass_inst_executed_op_texture)},
            {"loads_to_l1_bytes", metric_to_json(texture_loads_to_l1_bytes)},
            {"loads_l1_cache_hit_perc", metric_to_json(m.l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate)},
            {"loads_l1_to_l2_bytes", metric_to_json(texture_loads_l1_to_l2_bytes)},
        }}
    };
}

void load_data_memory_flow(const kernel_metrics &all_metrics)
{
    const auto &m = all_metrics.metrics_list;
    // std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

    // ---------------- GLOBAL and LOCAL LOAD OPERATIONS ---------------------
    // involves global memory, local memory, L1, L2, DRAM
    // Currently, this function is only called for kernels that have register spilling occurrence, so we will only consider local memory load operations here. 
    print_quantity("Kernel ---- request load data ----> Global Memory ", m.sm__sass_inst_executed_op_global_ld, " instructions"); // add local memory together (?)

    const auto global_loads_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_lsu_mem_global_op_ld, 32.0);
    const auto global_loads_l1_miss_perc = missed(Metric{100.0}, m.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate);
    const auto requests_l1_l2_global_ld = missed(global_loads_to_l1_bytes, m.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate);

    print_quantity("Global memory ---- request load data ----> L1 cache ", global_loads_to_l1_bytes, " bytes");
    print_quantity("L1 Cache miss % (due to global memory load request) ", global_loads_l1_miss_perc, " %");
    print_quantity("L1 cache ---- request load data ----> L2 cache (due to global memory load request) ", requests_l1_l2_global_ld, " bytes");

    std::cout << "Local memory used in case of register spilling . . ." << std::endl;
    const auto local_loads_to_l1_bytes = scale(m.l1tex__t_sectors_pipe_lsu_mem_local_op_ld, 32.0);
    const auto local_loads_l1_miss_perc = missed(Metric{100.0}, m.l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate);
    const auto requests_l1_l2_local_ld = missed(local_loads_to_l1_bytes, m.l1tex__t_sector_pipe_lsu_mem_local_op_ld_hit_rate);

    print_quantity("Local memory ---- request load data ----> L1 cache ", local_loads_to_l1_bytes, " bytes");
    print_quantity("L1 Cache miss % (due to local memory load request) ", local_loads_l1_miss_perc, " %");
    print_quantity("L1 cache ---- request load data ----> L2 cache (due to local memory load request) ", requests_l1_l2_local_ld, " bytes");

    const auto loads_l2_miss_perc = difference(Metric{100.0},ratio(m.lts__t_sectors_srcunit_tex_op_read_lookup_hit, m.lts__t_sectors_srcunit_tex_op_read, 100.0)); // multiply by 100 to get percentage
    print_quantity("L2 Cache miss % (due to L1 load data request) ", loads_l2_miss_perc, " %");

    // Check overall L1TEX sector hit rate for load operations (global + local)
    print_quantity("Overall L1TEX sector hit rate: ", m.l1tex__t_sector_hit_rate, "%");
}

void atomic_data_memory_flow(const kernel_metrics &all_metrics)
{
    // std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

    // ---------------- ATOMIC OPERATIONS ---------------------
    // involves shared memory, global memory, L1, L2, DRAM
    Metric l1_bytes, l1_hit_rate, l2_bytes, l2_hit_rate, l2_miss_bytes;
    calculate_atomic_memory_flow(all_metrics, l1_bytes, l1_hit_rate, l2_bytes, l2_hit_rate, l2_miss_bytes);

    print_quantity("Global memory ---- request reduction/atomic data ----> L1 cache ", l1_bytes, " bytes");
    print_quantity("L1 Cache miss % (due to global memory atomic request) ", difference(Metric{100.0}, l1_hit_rate));
    print_quantity("L1 cache ---- request atomic data ----> L2 cache (due to global memory atomic request) ", l2_bytes, " bytes");

    print_quantity("L2 Cache miss % (due to L1 atomic data request) ", difference(Metric{100.0}, l2_hit_rate));
    print_quantity("L2 cache ---- request atomic data ----> DRAM ", l2_miss_bytes, " bytes");

    std::cout << "Incase using shared memory for atomics . . . " << std::endl;
    print_quantity("Kernel ---- request atomic data ----> Shared Memory ", all_metrics.metrics_list.sm__sass_data_bytes_mem_shared_op_atom, " bytes");
}

void texture_data_memory_flow(const kernel_metrics &all_metrics)
{
    // std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

    // ---------------- TEXTURE LOAD OPERATIONS ---------------------
    // involves texture memory, L1, L2
    print_quantity("Overall L1TEX sector hit rate: ", all_metrics.metrics_list.l1tex__t_sector_hit_rate, "%");
    print_quantity("Kernel ---- request load data ----> Texture Memory ", all_metrics.metrics_list.sm__sass_inst_executed_op_texture, " instructions");

    print_quantity("Texture memory ---- request load data ----> L1 cache ", scale(all_metrics.metrics_list.l1tex__t_sectors_pipe_tex_mem_texture_op_tex, 32.0), " bytes");
    print_quantity("L1 Cache miss % (due to texture memory load request) ", difference(Metric{100.0}, all_metrics.metrics_list.l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate));
    auto requests_l1_l2_texture_ld = missed(scale(all_metrics.metrics_list.l1tex__t_sectors_pipe_tex_mem_texture_op_tex, 32.0), all_metrics.metrics_list.l1tex__t_sector_pipe_tex_mem_texture_op_tex_hit_rate);
    print_quantity("L1 cache ---- request load data ----> L2 cache (due to texture memory load request) ", requests_l1_l2_texture_ld, " bytes"); // add local memory together (?)

    const auto &hits = all_metrics.metrics_list.lts__t_sectors_srcunit_tex_op_read_lookup_hit;
    const auto &total = all_metrics.metrics_list.lts__t_sectors_srcunit_tex_op_read;
    print_quantity("L2 read sector hit rate (from L1TEX, all destinations): ", ratio(hits, total, 100.0), "%");
}

void shared_data_memory_flow(const kernel_metrics &all_metrics)
{
    // std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

    // ---------------- SHARED MEMORY LOAD OPERATIONS ---------------------
    // involves shared memory
    print_quantity("Kernel ---- request load data ----> Shared Memory ", all_metrics.metrics_list.sm__sass_inst_executed_op_shared_ld, " instructions");
}

void bypass_L1(const kernel_metrics &all_metrics)
{
    std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

    // Set the thresholds to 0 for display in stdout
    double threshold_l1_hit = 40.0;         // assuming threshold of L1 cache hit rate 40%
    double threshold_l1_l2_bandwidth = 0.0; // assuming threshold of L1-L2 bandwidth compared to average peak sustained 40%
    // if (all_metrics.metrics_list.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate < threshold_l1_hit)
    {
        // A memory "request" is an instruction which accesses memory, and a "transaction" is the movement of a unit of data between two regions of memory.
        print_quantity("Low L1 cache hit: ", all_metrics.metrics_list.l1tex__t_sector_pipe_lsu_mem_global_op_ld_hit_rate, " %");

        if (all_metrics.metrics_list.l1tex__m_xbar2l1tex_read_sectors_mem_lg_op_ld_bandwidth && *all_metrics.metrics_list.l1tex__m_xbar2l1tex_read_sectors_mem_lg_op_ld_bandwidth > threshold_l1_l2_bandwidth)
        {
            print_quantity("High L1-L2 bandwidth wrt to sustained peak load : ", all_metrics.metrics_list.l1tex__m_xbar2l1tex_read_sectors_mem_lg_op_ld_bandwidth, " %");
            /*
            Check https://docs.nvidia.com/nsight-compute/ProfilingGuide/
            % Peak to L2: Percentage of peak utilization of the L1-to-XBAR interface, used to send L2 cache requests.
            If this number is high, the workload is likely dominated by scattered {writes, atomics, reductions},
            which can increase the latency and cause warp stalls.
            */
            print_quantity("L1 bytes transacted per request made: ", scale(all_metrics.metrics_list.l1tex__average_t_sectors_per_request_pipe_lsu_mem_global_op_ld, 32.0), " bytes/request");
            std::cout << "For low L1 cache hit, high L1-l2 bandwidth and high L1 transactions per request, consider bypassing L1 and go directly to L2" << std::endl;
        }
    }
}

/**
 * @brief
 * coal_eff - percentage of threads in a warp that make use of a particular load operation
 * excess_sectors_global - additional amount of data transferred from L2 to L1 compared to what was loaded from L1 to the threads
 */
void coalescing_efficiency(const kernel_metrics &all_metrics)
{
    std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

    // coalescing_efficiency is given as ratio of total number of global memory instructions executed to corresponding number of global memory transactions issued
    // https://link.springer.com/content/pdf/10.1007/s10766-022-00729-2.pdf?pdf=button%20sticky
    auto coal_eff = ratio(all_metrics.metrics_list.smsp__inst_executed_op_global_ld, all_metrics.metrics_list.l1tex__t_sectors_pipe_lsu_mem_global_op_ld);
    // auto coal_eff_threshold = 0.04;     // threshold set for almost fully divergent code (which is 1 thread/32 threads ~ 3%)
    auto coal_eff_threshold = 0.9; // for demo purposes, set at 90%
    // if (coal_eff < coal_eff_threshold)
    {
        print_quantity("Low Coalescing efficiency: ", scale(coal_eff, 100.0), " %");
        // For global memory coalescing
        auto excess_sectors_global = difference(all_metrics.metrics_list.memory_l2_theoretical_sectors_global, all_metrics.metrics_list.memory_l2_theoretical_sectors_global_ideal);
        if (excess_sectors_global && *excess_sectors_global > 0.0)
        {
            print_quantity("Excessive bytes requested in L2 from global memory: ", scale(excess_sectors_global, 32.0), " bytes. This can be due to uncoalesced access to global memory");
        }
        // For shared memory coalescing
        auto excess_sectors_shared = difference(all_metrics.metrics_list.memory_l1_wavefronts_shared, all_metrics.metrics_list.memory_l1_wavefronts_shared_ideal);
        if (excess_sectors_shared && *excess_sectors_shared > 0.0)
        {
            print_quantity("Excessive bytes requested in L1 from shared memory: ", scale(excess_sectors_shared, 32.0), " bytes. This can be due to uncoalesced access to shared memory");
            // DOUBT: can we multiply by 32 to get the bytes? For the shared memory case, we get wavefronts and not sectors
        }
    }
}

void shared_memory_bank_conflict(const kernel_metrics &all_metrics)
{
    // std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;
    // https://github.com/Kobzol/hardware-effects-gpu/blob/master/bank-conflicts/README.md
    // Incase of bank conflicts, the shared memory efficiency will be quite low
    print_quantity("Shared memory efficiency for load operations: ", all_metrics.metrics_list.smsp__sass_average_data_bytes_per_wavefront_mem_shared_op_ld, " %");
    // Counts shared load bank conflicts across the kernel; it does not report the conflict degree of an individual access.
    print_quantity("Shared load bank conflicts: ", all_metrics.metrics_list.l1tex__data_bank_conflicts_pipe_lsu_mem_shared_op_ld, "");
}

// Used/unused metric analysis
// Copy the relevant parts of the analysis in the merge_analysis codes
// void stalls_static_analysis_relation(const kernel_metrics& all_metrics){
//     std::cout << "For kernel name: " << all_metrics.kernel_name << std::endl;

//     // map the SASS code static analysis with the kernel-level warp stall reasons
//     // global_mem_atomics_analysis
//     std::cout << "For global atomics, check LG Throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_lg_throttle_per_warp_active << " %" << std::endl;
//     std::cout << "For global atomics, check Long Scoreboard: " << all_metrics.metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active << " %" << std::endl;
//     std::cout << "For high values of the above stalls, advice user to use shared memory instead for atomics" << std::endl;
//     std::cout << "For shared atomics, check MIO throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_mio_throttle_per_warp_active << " %" << std::endl;

//     // datatype_conversions_analysis
//     std::cout << "For datatype conversions, check Tex Throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_tex_throttle_per_warp_active << " %" << std::endl;

//     // branches_detection
//     double branch_divergence_percent = all_metrics.metrics_list.sm__sass_branch_targets_threads_divergent/all_metrics.metrics_list.sm__sass_branch_targets;
//     std::cout << "Average number of branches that diverge: " << branch_divergence_percent << " %" << std::endl;

//     // register_spilling_analysis
//     std::cout << "For register spilling, check Long Scoreboard: " << all_metrics.metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active << " %" << std::endl;
//     auto local_load_store = all_metrics.metrics_list.smsp__inst_executed_op_local_ld + all_metrics.metrics_list.smsp__inst_executed_op_local_st;
//     int total_SM = 16;
//     auto estimated_l2_queries_lmem_allSM = 2*4*total_SM*((1-(all_metrics.metrics_list.l1tex__t_sector_hit_rate/100))*local_load_store);
//     auto total_l2_queries = all_metrics.metrics_list.lts__t_sectors_op_read + all_metrics.metrics_list.lts__t_sectors_op_write + all_metrics.metrics_list.lts__t_sectors_op_atom + all_metrics.metrics_list.lts__t_sectors_op_red;
//     auto l2_queries_lmem_percent = estimated_l2_queries_lmem_allSM/total_l2_queries;
//     std::cout << "Percentage of total L2 queries due to LMEM: " << l2_queries_lmem_percent << " %" << std::endl;
//     std::cout << "If the above percentage is high, it means the memory traffic between the SMs and L2 cache is mostly due to LMEM (need to contain register spills)" << std::endl;

//     // restrict_analysis
//     std::cout << "If using __restrict__ (constant memory), check IMC miss: " << all_metrics.metrics_list.smsp__warp_issue_stalled_imc_miss_per_warp_active << " %" << std::endl;

//     // use_texture_memory_analysis
//     std::cout << "If using texture memory, check Tex Throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_tex_throttle_per_warp_active << " %" << std::endl;
//     std::cout << "If using texture memory, check Long Scoreboard: " << all_metrics.metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active << " %" << std::endl;

//     // vectorized_analysis
//     std::cout << "For not fully utilizing required resources using non-vectorized load/store, check Long Scoreboard: " << all_metrics.metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active << " %" << std::endl;
//     std::cout << "Using vectorized load increases the register pressure and hence might affect occupancy" << std::endl;
//     std::cout << "Occupancy achieved: " << all_metrics.metrics_list.sm__warps_active << std::endl;

//    // use_shared_memory_analysis
//     std::cout << "If using shared memory, check Long Scoreboard: " << all_metrics.metrics_list.smsp__warp_issue_stalled_long_scoreboard_per_warp_active << " %" << std::endl;
//     std::cout << "If using shared memory, check MIO throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_mio_throttle_per_warp_active << " %" << std::endl;

//    // datatype_conversions
//    // https://forums.developer.nvidia.com/t/sass-for-f2i-and-i2f-conversions/238320/3
//      std::cout << "For F2F.F64.F32 conversions, check Tex throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_tex_throttle_per_warp_active << " %" << std::endl;
//      std::cout << "For I2F and F2F (32 bit only) conversions, check MIO throttle: " << all_metrics.metrics_list.smsp__warp_issue_stalled_mio_throttle_per_warp_active << " %" << std::endl;
//      std::cout << "For I2F and F2F (32 bit only) conversions, check Short Scoreboard: " << all_metrics.metrics_list.smsp__warp_issue_stalled_short_scoreboard_per_warp_active << " %" << std::endl;
// }

#endif // PARSER_METRICS_HPP