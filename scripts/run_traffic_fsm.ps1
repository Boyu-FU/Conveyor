param(
    [string[]]$Events = @('TIMER_TICK', 'TIMER_TICK', 'FAULT', 'RESET')
)

& "$PSScriptRoot\run_traffic_fsm.cmd" $Events
exit $LASTEXITCODE
