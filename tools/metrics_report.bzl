def _metrics_report_impl(ctx):
    output = ctx.actions.declare_file(ctx.label.name + ".txt")
    ctx.actions.write(
        output = output,
        content = "\n".join([
            "Build Dashboard",
            "cache_hit_rate=%s" % ctx.attr.cache_hit_rate,
            "failures=%d" % ctx.attr.failures,
            "slow_actions=%d" % ctx.attr.slow_actions,
            "",
        ]),
    )
    return [DefaultInfo(files = depset([output]))]

metrics_report = rule(
    implementation = _metrics_report_impl,
    attrs = {
        "cache_hit_rate": attr.string(mandatory = True),
        "failures": attr.int(default = 0),
        "slow_actions": attr.int(default = 0),
    },
    doc = "Generates a small text dashboard for build health metrics.",
)
