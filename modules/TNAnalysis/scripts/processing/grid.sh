function submit_grid_job()
{
  log_info "Submitting ${1//$OUTPUT_JOBS\/definitions\//}"

  pushd "$1" > /dev/null || exit
  ./grid_submit
  popd > /dev/null || exit
}


function submit_grid() {
  log_info "Processing datasets on the grid"

  local job_list=""
  for j in $VAR_processing_jobs; do
    job_info "$j"

    job_list="$job_list $(find "$OUTPUT_JOBS/definitions" -mindepth 1 -maxdepth 1 -type d -iname "user.${USER}*")"
  done

  local j
  for j in $job_list; do
    submit_grid_job "$j"
  done

  log_success "All jobs submitted."
  echo
}
