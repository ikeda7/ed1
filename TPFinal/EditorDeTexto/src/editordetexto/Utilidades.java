/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package editordetexto;

import java.awt.Color;
import java.awt.Container;
import java.awt.Image;
import java.net.URL;
import javax.swing.JScrollPane;
import javax.swing.JTextPane;
import javax.swing.text.BadLocationException;
import javax.swing.text.Document;
import java.util.ArrayList;
import javax.swing.ImageIcon;
import javax.swing.JButton;
import javax.swing.JMenuItem;
import javax.swing.text.AttributeSet;
import javax.swing.text.SimpleAttributeSet;
import javax.swing.text.StyleConstants;
import javax.swing.text.StyleContext;

/**
 *
 * @author Lucas
 */
public class Utilidades {

    public static void append(String linha, JTextPane areaTexto) {
        try {
            Document doc = areaTexto.getDocument();
            doc.insertString(doc.getLength(), linha, null);
        } catch (BadLocationException exc) {
            exc.printStackTrace();
        }
    }

    public static void viewNumeracaoInicio(boolean numeracao, JTextPane areaTexto, JScrollPane scroll) {
        if (numeracao) {
            scroll.setRowHeaderView(new TextLineNumber(areaTexto));
        } else {
            scroll.setRowHeaderView(null);
        }
    }

    public static void viewNumeracao(int contador, boolean numeracao, ArrayList<JTextPane> areaTexto, ArrayList<JScrollPane> scroll) {
        if (numeracao) {
            for (int i = 0; i < contador; i++) {
                scroll.get(i).setRowHeaderView(new TextLineNumber(areaTexto.get(i)));
            }
        } else {
            for (int i = 0; i < contador; i++) {
                scroll.get(i).setRowHeaderView(null);
            }
        }
    }

    //Aparência
    public static void aFundo(int contador, String tipo, int tamanho, ArrayList<JTextPane> lista) {
        if (tipo.equals("w")) {
            for (int i = 0; i < contador; i++) {
                lista.get(i).selectAll();

                StyleContext sc = StyleContext.getDefaultStyleContext();

                AttributeSet aset = sc.addAttribute(SimpleAttributeSet.EMPTY, StyleConstants.Foreground, Color.BLACK);

                aset = sc.addAttribute(aset, StyleConstants.FontFamily, "Arial");

                aset = sc.addAttribute(SimpleAttributeSet.EMPTY, StyleConstants.FontSize, tamanho);

                lista.get(i).setCharacterAttributes(aset, false);
                lista.get(i).setBackground(Color.WHITE);
                lista.get(i).setForeground(Color.BLACK);
            }
        } else if (tipo.equals("d")) {
            for (int i = 0; i < contador; i++) {
                lista.get(i).selectAll();

                StyleContext sc = StyleContext.getDefaultStyleContext();

                AttributeSet aset = sc.addAttribute(SimpleAttributeSet.EMPTY, StyleConstants.Foreground, Color.WHITE);

                aset = sc.addAttribute(aset, StyleConstants.FontFamily, "Arial");

                aset = sc.addAttribute(SimpleAttributeSet.EMPTY, StyleConstants.FontSize, tamanho);

                lista.get(i).setCharacterAttributes(aset, false);
                lista.get(i).setBackground(new Color(32, 33, 36));
                lista.get(i).setForeground(Color.WHITE);
            }
        }
    }

    //Botões
    public static JButton addButton(URL url, Object objRecipiente, String etiqueta) {
        JButton button = new JButton(new ImageIcon(new ImageIcon(url).getImage().getScaledInstance(20, 20, Image.SCALE_SMOOTH)));
        button.setToolTipText(etiqueta);
        ((Container) objRecipiente).add(button);
        return button;
    }

    //Tamanho texto
    public static void tamTexto(int tamanho, int contador, ArrayList<JTextPane> lista) {
        for (int i = 0; i < contador; i++) {
            lista.get(i).selectAll();

            StyleContext sc = StyleContext.getDefaultStyleContext();

            AttributeSet aset = sc.addAttribute(SimpleAttributeSet.EMPTY, StyleConstants.FontSize, tamanho);

            lista.get(i).setCharacterAttributes(aset, false);
        }
    }

    // Metodos bloqueio de items
    public static void ativaItems(JMenuItem j[]) {
        for (JMenuItem item : j) {
            item.setEnabled(true);
        }
    }
    
    public static void desativaItem(JMenuItem j[]){
        for(JMenuItem item : j){
            if(item == null){
                continue;
            }
            item.setEnabled(false);
        }
    }
}
