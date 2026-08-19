vier_sources = files(
  'startup.cc'
, 'version.cc'
, 'constants.cc'
, 'prelude.cc'
, 'parser.cc'
)

subdir('builtins')

executable('vier', vier_sources
           , install : true
           , include_directories : [ vier_hh_dir
                                   , toplevel_include_dir])
