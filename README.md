В PowerShell из папки `build.bat`. Собирает проект и создаёт `bin\differentiator.exe`.

```powershell
.\build.bat
```

Запуск `.exe`, чтобы взять производную по `x`.

```powershell
.\bin\differentiator.exe "(5 + x) / (y - 1)" x
```

Флаг `--dot` создаёт короче Graphiz.

```powershell
.\bin\differentiator.exe --dot "(5 + x) / (y - 1)" x
```
`draw.but` собирает созданные файлы Graphiz в картинки
