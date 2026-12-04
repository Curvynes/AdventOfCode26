
def main
    def barcodeReader(barcode)
        n = barcode.length

        for p in 1..n
            pattern = [nil] * p
            valid = true

            barcode.each_char.with_index do |color, i|
                next if color == "?"

                position = i % p

                if pattern[position].nil?
                    pattern[position] = color
                elsif pattern[position] != color
                    valid = false
                    break
                end
            end

            if valid
                return p
            end
        end

        return n
    end

    def fileReader(fileName)
        File.readlines(fileName, chomp: true)
    rescue SystemCallError, IOError => e
        warn "#{fileName}: #{e.class}: #{e.message}"
        []
    end

    barcode = fileReader("C:\\AdventOfCode26\\Day4\\barcode_big.txt")

    total = 0

    for code in barcode
        result = barcodeReader(code)
        total += result
    end

    puts "#{total}"
end

main
