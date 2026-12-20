if [ -z "$1" ]
then
    echo "Укажите название пакета (например: mc, zsh или htop)"
    exit 1
fi

echo "Markdown отчёт для пакета: $1"

apt download "$1"
FILE_NAME=$(ls "$1"*.deb)

mkdir my_data my_META
dpkg -x "$FILE_NAME" my_data
dpkg -e "$FILE_NAME" my_META

text="
$(figlet -f banner "$1" | sed 's/^/    /')

$(apt show "$1" 2>/dev/null | sed 's/$/  /' | sed -E 's/(^\b.+?:) /**\1** /g')

# Структура пакета

$(tree -L 3 my_data | sed 's/^/    /')
"

if [ -f "my_META/preinst" ]
then
    text="$text
## Файл Preinst

$(sed 's/^/    /' my_META/preinst)
"
fi

if [ -f "my_META/postinst" ]
then
    text="$text
## Файл Postinst

$(sed 's/^/    /' my_META/postinst)
"
fi

if [ -f "my_META/prerm" ]
then
    text="$text
## Файл Prerm

$(sed 's/^/    /' my_META/prerm)
"
fi

if [ -f "my_META/postrm" ]
then
    text="$text
## Файл Postrm

$(sed 's/^/    /' my_META/postrm)
"
fi

echo "$text" > "MARKDOWN.md"

rm -rf "$FILE_NAME" my_data my_META
