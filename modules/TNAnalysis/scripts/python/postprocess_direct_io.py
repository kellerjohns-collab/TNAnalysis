import glob
import os
import re


def get_root_files(analysis_ntuples_dir: str, group_regex_dct: dict[str, str]) -> dict[str, list[str]]:
    root_files_dct: dict[str, list[str]] = {k: [] for k in group_regex_dct.keys()}

    for file in glob.glob(os.path.join(analysis_ntuples_dir, "*.root")):
        for k in root_files_dct.keys():
            if k in file:
                root_files_dct[k].append(file)
                break

    return root_files_dct


def get_root_file_inputs(root_files_dct: dict[str, list[str]]) -> dict[str, list[str]]:
    root_file_inputs_dct: dict[str, list[str]] = {k: [] for k in root_files_dct.keys()}

    for process, root_files in root_files_dct.items():
        for root_file in root_files:
            with open(root_file, "r") as f:
                lines = f.readlines()
                root_file_input = lines[0].strip()

            root_file_inputs_dct[process].append(root_file_input)

    return root_file_inputs_dct


def extract_group(file_name: str, process: str, group_regex_dct: dict[str, str]) -> str | None:
    match = re.search(group_regex_dct[process], file_name)

    if match:
        group = str(match.group(1))
    else:
        group = None

    return group


def group_files_by_regex(
    root_files_dct: dict[str, list[str]],
    root_file_inputs_dct: dict[str, list[str]],
    group_regex_dct: dict[str, str],
    process_postfix: str,
) -> dict[str, dict[str, list[str]]]:

    root_files_group_dct: dict[str, dict[str, list[str]]] = {k: {} for k in group_regex_dct.keys()}

    for process in group_regex_dct.keys():
        files, inputs = root_files_dct[process], root_file_inputs_dct[process]

        for file, file_input in zip(files, inputs):
            group = extract_group(file_input, process, group_regex_dct)

            if group is None:
                continue

            if group in file:
                continue

            file_postifx = os.path.basename(file).split(".")[0].split(process)[1]
            if file_postifx != f"_{process_postfix}":
                continue

            if group not in root_files_group_dct[process]:
                root_files_group_dct[process][group] = []

            root_files_group_dct[process][group].append(file)

    return root_files_group_dct


def rename_as_group_files(
    root_files_group_dct: dict[str, dict[str, list[str]]],
    optional_group: str | None
)-> dict[str, list[str]]:

    new_file_names_dct: dict[str, list[str]] = {k: [] for k in root_files_group_dct.keys()}

    for process, files_dct in root_files_group_dct.items():
        idx, idx_exists = 1, 0
        for group, group_files_lst in files_dct.items():
            for group_file in group_files_lst:
                split_group_file = group_file.split(process)

                if optional_group is None:
                    prefix = f"{split_group_file[0]}{process}_{group}"
                else:
                    prefix = f"{split_group_file[0]}{process}_{optional_group}"

                suffix_lst: list = split_group_file[1].split(".")
                suffix_lst[-2] = str(idx)

                suffix = ".".join(suffix_lst)

                new_group_file = f"{prefix}{suffix}"

                if not os.path.exists(new_group_file):
                    os.system(f"cp {group_file} {new_group_file}")
                else:
                    idx_exists += 1

                new_file_name = os.path.basename(new_group_file).split(".")[0]

                if new_file_name not in new_file_names_dct[process]:
                    new_file_names_dct[process].append(new_file_name)

                idx += 1

        print(f"Copied {idx - idx_exists - 1} files for process {process} with {idx_exists} files already copied.")

    return new_file_names_dct


def postprocess_direct_io(
    ntuples_dir: str, group_regex_dct: dict[str, str], group: str | None, process_postfix: str
) -> dict[str, list[str]]:

    root_files_dct = get_root_files(ntuples_dir, group_regex_dct)
    root_file_inputs_dct = get_root_file_inputs(root_files_dct)
    root_files_group_dct = group_files_by_regex(root_files_dct, root_file_inputs_dct, group_regex_dct, process_postfix)

    new_file_names_dct = rename_as_group_files(root_files_group_dct, group)

    return new_file_names_dct


def postprocess_direct_io_metadata(analysis_ntuples_dir: str, new_file_names_dct: dict[str, list[str]]) -> None:
    metadata_path = os.path.join(analysis_ntuples_dir, "metadata")

    root_files_metadata_dct = get_root_files(metadata_path, group_regex_dct)

    metadata_files = []
    for process, root_file_metadata_lst in root_files_metadata_dct.items():
        for root_file_metadata in root_file_metadata_lst:
            if root_file_metadata.endswith(f"{process}_MC.root"):
                metadata_files.append(root_file_metadata)
                break

    for process, source in zip(new_file_names_dct.keys(), metadata_files):
        n_links, n_exists = 0, 0
        for new_name in new_file_names_dct[process]:
            target = os.path.join(os.path.dirname(source), f"{new_name}.root")

            if not os.path.exists(target):
                os.system(f"cp {source} {target}")
                n_links += 1
            else:
                n_exists += 1

        print(f"Copied {n_links} files for process {process} with {n_exists} files already copied.")


def validate_group_regex(regex: str) -> None:
    p_count = regex.count("(") + regex.count(")")

    def regex_error(msg):
        return f"Invalid regex '{regex}': {msg}"

    if p_count == 0:
        raise ValueError(regex_error("No groups!"))

    if p_count % 2 != 0:
        raise ValueError(regex_error("Unmatched groups!"))

    if p_count > 2:
        raise ValueError(regex_error("Too many groups!"))


if __name__ == "__main__":
    import argparse

    analysis_ntuples_dir = os.environ["ANALYSIS_NTUPLES_DIR"]

    parser = argparse.ArgumentParser(
        prog="Postprocess Direct I/O",
        description="Postprocessing for Direct I/O root files and metadata. Run after all the other direct I/O setup.",
    )

    parser.add_argument(
        "-p",
        "--process",
        nargs="+",
        type=str,
        help="Names of the main physics processes.",
        required=True,
    )
    parser.add_argument(
        "-r",
        "--regex",
        nargs="+",
        type=str,
        help="Per process regex to group by.",
        required=True,
    )
    parser.add_argument(
        "-g",
        "--group",
        type=str,
        help="Name to use for regex-matched files. If not provided, the group name is extracted from the regex match.",
        required=False,
        default=None,
    )
    parser.add_argument(
        "-x",
        "--postfix",
        type=str,
        help="Process postfix. For example 'full' or 'MC'. New name is inserted before postfix and after process.",
        default="MC",
    )

    args = parser.parse_args()

    process_lst, regex_lst, group, process_postfix = args.process, args.regex, args.group, args.postfix

    if len(process_lst) != len(regex_lst):
        raise ValueError("Number of processes and regex expressions must be the same!")

    for regex in regex_lst:
        validate_group_regex(regex)

    group_regex_dct = {k: v for k, v in zip(process_lst, regex_lst)}

    print(f"Postprocessing direct I/O files for {analysis_ntuples_dir}...")
    new_file_names_dct = postprocess_direct_io(analysis_ntuples_dir, group_regex_dct, group, process_postfix)

    print(f"Postprocessing direct I/O files for {analysis_ntuples_dir}/rucio...")
    _ = postprocess_direct_io(os.path.join(analysis_ntuples_dir, "rucio"), group_regex_dct, group, process_postfix)

    print(f"Postprocessing metadata files for {analysis_ntuples_dir}...")
    postprocess_direct_io_metadata(analysis_ntuples_dir, new_file_names_dct)

    print(f"Postprocessing metadata files for {analysis_ntuples_dir}/rucio...")
    postprocess_direct_io_metadata(os.path.join(analysis_ntuples_dir, "rucio"), new_file_names_dct)
