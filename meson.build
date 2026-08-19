project('vier', 'cpp'
        , version : '0.1.0'
        , default_options : [ 'warning_level=3'
                            , 'cpp_std=c++26'])

toplevel_include_dir = include_directories('.')
cdat = configuration_data()

vier_version = meson.project_version()
vier_major_v = vier_version.split('.')[0].to_int()
vier_minor_v = vier_version.split('.')[1].to_int()
vier_patch_v = vier_version.split('.')[2].to_int()
cdat.set('VIER_MAJOR', vier_major_v)
cdat.set('VIER_MINOR', vier_minor_v)
cdat.set('VIER_PATCH', vier_patch_v)
configure_file(output : 'buildInformation.hh'
              , configuration : cdat)

subdir('hh')
subdir('cc')
