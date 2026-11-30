@echo off
msbuild .\uptime\uptime.vcxproj /t:Clean;Build /p:Configuration=Release /p:Platform=x64
